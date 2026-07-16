#include "handlersMemoria.h"
#include <contexto/contexto.h>

void handle_crear_proceso(t_buffer* buffer, int socket_cliente, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    uint32_t longitud = buffer_leer_uint32(buffer);
    char* path_relativo = buffer_leer_string(buffer, longitud);

    char* path_absoluto = string_from_format("%s/%s", valoresMemory.sctriptsBasePath, path_relativo);

    bool instrucciones_ok = crear_proceso(pid, path_absoluto);

    if (!instrucciones_ok) {
        log_error(logger,
                "No se pudo crear el proceso PID %d porque no se cargaron sus instrucciones",
                pid);

        free(path_relativo);
        free(path_absoluto);

        t_paquete* resp = crear_paquete(SEGMENTO_ERROR);
        adherir_buffer(resp, 0);
        enviar_paquete(resp, socket_cliente);
        return;
    }

    crear_contexto(pid);

    log_info(logger, "## PID: %d - Proceso Creado", pid);

    free(path_relativo);
    free(path_absoluto);

    t_paquete* resp = crear_paquete(PROCESO_CREADO_OK);
    adherir_buffer(resp, 0);
    enviar_paquete(resp, socket_cliente);
}

void handle_pedir_instruccion(int socket_cliente, t_buffer* buffer, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    uint32_t pc = buffer_leer_uint32(buffer);

    // Retardo obligatorio
    usleep(valoresMemory.instructionDelay * 1000);

    char* instruccion = obtener_instruccion(pid, pc);
    char* a_enviar = (instruccion == NULL) ? "EXIT" : instruccion;

    log_info(logger,"## PID: %d - Obtener instrucción: %d - Instrucción: %s", pid, pc, a_enviar);

    t_paquete* resp = crear_paquete(RESPUESTA_INSTRUCCION);
    adherir_buffer(resp, sizeof(uint32_t) + strlen(a_enviar) + 1);
    buffer_agregar_string(resp->buffer, a_enviar);
    enviar_paquete(resp, socket_cliente);
}

void handle_pedir_contexto(int socket_cliente, t_buffer* buffer, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    t_contexto_ejecucion* ctx = obtener_contexto(pid);

    if(ctx == NULL) {
        log_warning(logger, "No existe contexto para el proceso %d", pid);
        return;
    }

    int cantidad_segmentos = list_size(ctx->tabla_segmentos->segmentos);
    uint32_t tam_segmentos = cantidad_segmentos * 3 * sizeof(uint32_t);

    t_paquete* resp = crear_paquete(RESPUESTA_CONTEXTO);
    adherir_buffer(resp, 32 + sizeof(uint32_t) + tam_segmentos);

    buffer_agregar_uint32(resp->buffer, ctx->registros.pc);
    buffer_agregar_uint8(resp->buffer, ctx->registros.ax);
    buffer_agregar_uint8(resp->buffer, ctx->registros.bx);
    buffer_agregar_uint8(resp->buffer, ctx->registros.cx);
    buffer_agregar_uint8(resp->buffer, ctx->registros.dx);
    buffer_agregar_uint32(resp->buffer, ctx->registros.eax);
    buffer_agregar_uint32(resp->buffer, ctx->registros.ebx);
    buffer_agregar_uint32(resp->buffer, ctx->registros.ecx);
    buffer_agregar_uint32(resp->buffer, ctx->registros.edx);
    buffer_agregar_uint32(resp->buffer, ctx->registros.si);
    buffer_agregar_uint32(resp->buffer, ctx->registros.di);

    buffer_agregar_uint32(resp->buffer, (uint32_t) cantidad_segmentos);
    for (int i = 0; i < cantidad_segmentos; i++) {
        t_segmento* seg = list_get(ctx->tabla_segmentos->segmentos, i);
        buffer_agregar_uint32(resp->buffer, seg->id);
        buffer_agregar_uint32(resp->buffer, seg->base);
        buffer_agregar_uint32(resp->buffer, seg->limite);
    }

    enviar_paquete(resp, socket_cliente);
}

void handle_actualizar_contexto(t_buffer* buffer) {
    t_contexto_ejecucion nuevo_ctx;
    nuevo_ctx.pid = buffer_leer_uint32(buffer);
    nuevo_ctx.registros.pc = buffer_leer_uint32(buffer);
    nuevo_ctx.registros.ax = buffer_leer_uint8(buffer);
    nuevo_ctx.registros.bx = buffer_leer_uint8(buffer);
    nuevo_ctx.registros.cx = buffer_leer_uint8(buffer);
    nuevo_ctx.registros.dx = buffer_leer_uint8(buffer);
    nuevo_ctx.registros.eax = buffer_leer_uint32(buffer);
    nuevo_ctx.registros.ebx = buffer_leer_uint32(buffer);
    nuevo_ctx.registros.ecx = buffer_leer_uint32(buffer);
    nuevo_ctx.registros.edx = buffer_leer_uint32(buffer);
    nuevo_ctx.registros.si = buffer_leer_uint32(buffer);
    nuevo_ctx.registros.di = buffer_leer_uint32(buffer);

    actualizar_contexto(&nuevo_ctx);
}

void handle_memoria_libre(int socket_cliente) {
    t_paquete* resp = crear_paquete(RESPUESTA_ESPACIO_LIBRE);
    adherir_buffer(resp, sizeof(uint32_t));
    buffer_agregar_uint32(resp->buffer, espacio_libre_total());
    enviar_paquete(resp, socket_cliente);
}

static bool traducir_logica_a_fisica_memory(
    uint32_t pid,
    uint32_t direccion_logica,
    uint32_t tamanio,
    uint32_t* direccion_fisica
) {
    t_contexto_ejecucion* ctx = obtener_contexto(pid);

    if (ctx == NULL || ctx->tabla_segmentos == NULL) {
        return false;
    }

    uint32_t id_segmento = direccion_logica / valoresMemory.segmentMaxSize;
    uint32_t desplazamiento = direccion_logica % valoresMemory.segmentMaxSize;

    for (int i = 0; i < list_size(ctx->tabla_segmentos->segmentos); i++) {
        t_segmento* segmento = list_get(ctx->tabla_segmentos->segmentos, i);

        if (segmento->id == id_segmento) {
            uint32_t tamanio_segmento = segmento->limite - segmento->base;

            if (desplazamiento + tamanio > tamanio_segmento) {
                return false;
            }

            *direccion_fisica = segmento->base + desplazamiento;
            return true;
        }
    }

    return false;
}

void handle_lectura_memoria_logica(int socket_cliente, t_buffer* buffer, t_log* logger)
{
    uint32_t pid = buffer_leer_uint32(buffer);
    uint32_t direccion_logica = buffer_leer_uint32(buffer);
    uint32_t tamanio = buffer_leer_uint32(buffer);

    uint32_t direccion_fisica = 0;

    bool traduccion_ok = traducir_logica_a_fisica_memory(
        pid,
        direccion_logica,
        tamanio,
        &direccion_fisica
    );

    if (!traduccion_ok) {
        // ¿La traducción falló porque el segmento está suspendido en SWAP?
        // Entonces leemos directo desde la imagen swapeada y respondemos con los datos.
        void* datos_swap = malloc(tamanio);
        if (datos_swap != NULL &&
            leer_de_swap_suspendido(pid, direccion_logica, tamanio, datos_swap, logger)) {
            t_paquete* resp = crear_paquete(LECTURA_OK);
            adherir_buffer(resp, tamanio);
            agregar_a_buffer(resp->buffer, (char*) datos_swap, tamanio);
            enviar_paquete(resp, socket_cliente);
            free(datos_swap);
            return;
        }
        if (datos_swap != NULL) free(datos_swap);
        // No estaba en swap (o falló el swap): error genuino, flujo original.
        log_error(
            logger,
            "## PID: %d - Error al traducir lectura lógica. DL: %d - Tamaño: %d",
            pid,
            direccion_logica,
            tamanio
        );
        t_paquete* resp = crear_paquete(LECTURA_ERROR);
        adherir_buffer(resp, 0);
        enviar_paquete(resp, socket_cliente);
        return;
    }

    void* datos_leidos = malloc(tamanio);

    bool ok = rw_fisica(
        direccion_fisica,
        tamanio,
        datos_leidos,
        false,
        logger
    );

    if (ok) {
        log_info(
            logger,
            "## PID: %d - Lectura - Dir. Física: %d - Tamaño: %d",
            pid,
            direccion_fisica,
            tamanio
        );

        t_paquete* resp = crear_paquete(LECTURA_OK);
        adherir_buffer(resp, tamanio);
        agregar_a_buffer(resp->buffer, datos_leidos, tamanio);
        enviar_paquete(resp, socket_cliente);
    }
    else {
        t_paquete* resp = crear_paquete(LECTURA_ERROR);
        adherir_buffer(resp, 0);
        enviar_paquete(resp, socket_cliente);
    }

    free(datos_leidos);
}

void handle_escritura_memoria_logica(int socket_cliente, t_buffer* buffer, t_log* logger)
{
    uint32_t pid = buffer_leer_uint32(buffer);
    uint32_t direccion_logica = buffer_leer_uint32(buffer);
    uint32_t tamanio = buffer_leer_uint32(buffer);

    void* datos_a_escribir = malloc(tamanio);
    leer_de_buffer(buffer, datos_a_escribir, tamanio);

    uint32_t direccion_fisica = 0;

    bool traduccion_ok = traducir_logica_a_fisica_memory(
        pid,
        direccion_logica,
        tamanio,
        &direccion_fisica
    );

        if (!traduccion_ok) {
        // ¿La traducción falló porque el segmento está suspendido en SWAP?
        // Entonces escribimos directo sobre la imagen swapeada y respondemos OK.
            if (escribir_en_swap_suspendido(pid, direccion_logica, tamanio, datos_a_escribir, logger)) {
                free(datos_a_escribir);
                t_paquete* resp = crear_paquete(ESCRITURA_OK);
                adherir_buffer(resp, 0);
                enviar_paquete(resp, socket_cliente);
                return;
            }
            // No estaba en swap (o falló el swap): error genuino, flujo original.
            log_error(
                logger,
                "## PID: %d - Error al traducir escritura lógica. DL: %d - Tamaño: %d",
                pid,
                direccion_logica,
                tamanio
            );
            free(datos_a_escribir);
            t_paquete* resp = crear_paquete(ESCRITURA_ERROR);
            adherir_buffer(resp, 0);
            enviar_paquete(resp, socket_cliente);
            return;
        }

    bool ok = rw_fisica(
        direccion_fisica,
        tamanio,
        datos_a_escribir,
        true,
        logger
    );

    if (ok) {
        log_info(
            logger,
            "## PID: %d - Escritura - Dir. Física: %d - Tamaño: %d",
            pid,
            direccion_fisica,
            tamanio
        );

        t_paquete* resp = crear_paquete(ESCRITURA_OK);
        adherir_buffer(resp, 0);
        enviar_paquete(resp, socket_cliente);
    }
    else {
        t_paquete* resp = crear_paquete(ESCRITURA_ERROR);
        adherir_buffer(resp, 0);
        enviar_paquete(resp, socket_cliente);
    }

    free(datos_a_escribir);
}

void handle_lectura_memoria(int socket_cliente, t_buffer* buffer, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    uint32_t dir_fisica = buffer_leer_uint32(buffer);
    uint32_t tamanio = buffer_leer_uint32(buffer);

    void* datos_leidos = malloc(tamanio);
    bool ok = rw_fisica(dir_fisica, tamanio, datos_leidos, false, logger);

    if (ok) {
        log_info(logger, "## PID: %d Lectura Dir. Física: %d Tamaño: %d", pid, dir_fisica, tamanio);
        t_paquete* resp = crear_paquete(LECTURA_OK);
        adherir_buffer(resp, tamanio);
        agregar_a_buffer(resp->buffer, datos_leidos, tamanio);
        enviar_paquete(resp, socket_cliente);
    } else {
        t_paquete* resp = crear_paquete(LECTURA_ERROR);
        adherir_buffer(resp, 0);
        enviar_paquete(resp, socket_cliente);
    }
    free(datos_leidos);
}

void handle_escritura_memoria(int socket_cliente, t_buffer* buffer, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    uint32_t dir_fisica = buffer_leer_uint32(buffer);
    uint32_t tamanio = buffer_leer_uint32(buffer);
    
    void* datos_a_escribir = malloc(tamanio);
    leer_de_buffer(buffer, datos_a_escribir, tamanio);

    bool ok = rw_fisica(dir_fisica, tamanio, datos_a_escribir, true, logger);

    if (ok) {
        log_info(logger, "## PID: %d Escritura Dir. Física: %d Tamaño: %d", pid, dir_fisica, tamanio);
        t_paquete* resp = crear_paquete(ESCRITURA_OK);
        adherir_buffer(resp, 0);
        enviar_paquete(resp, socket_cliente);
    } else {
        t_paquete* resp = crear_paquete(ESCRITURA_ERROR);
        adherir_buffer(resp, 0);
        enviar_paquete(resp, socket_cliente);
    }
    free(datos_a_escribir);
}

void handle_crear_segmento(int socket_cliente, t_buffer* buffer, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    uint32_t id_segmento = buffer_leer_uint32(buffer);
    uint32_t tamanio = buffer_leer_uint32(buffer);

    t_contexto_ejecucion* ctx = obtener_contexto(pid);

    if (ctx == NULL || ctx->tabla_segmentos == NULL) {
        log_error(logger,
                "## PID: %d - Error al crear segmento %d: no existe contexto",
                pid,
                id_segmento);

        t_paquete* resp = crear_paquete(SEGMENTO_ERROR);
        adherir_buffer(resp, 0);
        enviar_paquete(resp, socket_cliente);
        return;
    } 

    t_hueco* hueco = buscar_hueco(tamanio);

    if (hueco != NULL) {
        t_segmento* nuevo_seg = malloc(sizeof(t_segmento));
        nuevo_seg->id = id_segmento;
        nuevo_seg->base = hueco->base;
        nuevo_seg->limite = hueco->base + tamanio;
        
        list_add(ctx->tabla_segmentos->segmentos, nuevo_seg);
        
        log_info(logger, "## PID: %d Segmento Creado %d Tamaño: %d", pid, id_segmento, tamanio);

        hueco->base += tamanio;
        if (hueco->base == hueco->limite) {
            list_remove_element(huecos_libres, hueco);
            free(hueco);
        }

        t_paquete* resp = crear_paquete(SEGMENTO_CREADO_OK);
        adherir_buffer(resp, 0);
        enviar_paquete(resp, socket_cliente);

    } else {
        if (espacio_libre_total() >= tamanio) {
            log_info(logger, "## Fragmentación detectada. Solicitando Compactación al Scheduler");
            t_paquete* resp = crear_paquete(SEGMENTO_NECESITA_COMPACTACION);
            adherir_buffer(resp, 0);
            enviar_paquete(resp, socket_cliente);
        } else {
            log_warning(logger, "## PID: %d - Out of Memory al intentar crear segmento %d", pid, id_segmento);
            t_paquete* resp = crear_paquete(SEGMENTO_SIN_MEMORIA);
            adherir_buffer(resp, 0);
            enviar_paquete(resp, socket_cliente);
        }
    }
}

void handle_eliminar_segmento(int socket_cliente, t_buffer* buffer, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    uint32_t id_segmento = buffer_leer_uint32(buffer);

    t_contexto_ejecucion* ctx = obtener_contexto(pid);

    if (ctx == NULL || ctx->tabla_segmentos == NULL) {
        log_error(logger,
                  "## PID: %d - Error al eliminar segmento %d: no existe contexto",
                  pid,
                  id_segmento);

        t_paquete* resp = crear_paquete(SEGMENTO_ERROR);
        adherir_buffer(resp, 0);
        enviar_paquete(resp, socket_cliente);
        return;
    }

    t_segmento* seg = NULL;

    for (int i = 0; i < list_size(ctx->tabla_segmentos->segmentos); i++) {
        t_segmento* actual = list_get(ctx->tabla_segmentos->segmentos, i);

        if (actual->id == id_segmento) {
            seg = list_remove(ctx->tabla_segmentos->segmentos, i);
            break;
        }
    }

    if (seg != NULL) {
        if (seg->limite > seg->base) {
            agregar_hueco_libre(seg->base, seg->limite);
        }

        log_info(logger,
                "## PID: %d - Segmento %d Eliminado (Base: %d, Límite: %d)",
                pid,
                id_segmento,
                seg->base,
                seg->limite);

        free(seg);

        t_paquete* resp = crear_paquete(SEGMENTO_ELIMINADO_OK);
        adherir_buffer(resp, 0);
        enviar_paquete(resp, socket_cliente);
    } else {
        log_error(logger,
                "## PID: %d - Error: Intentó eliminar segmento %d que no existe",
                pid,
                id_segmento);

        t_paquete* resp = crear_paquete(SEGMENTO_ERROR);
        adherir_buffer(resp, 0);
        enviar_paquete(resp, socket_cliente);
    }
}

void handle_suspender_proceso(int socket_cliente, t_buffer* buffer, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);

    bool ok = suspender_proceso(pid, logger);

    t_paquete* resp;

    if (ok) {
        log_info(logger, "## Proceso PID: %d Suspendido", pid);
        resp = crear_paquete(PROCESO_SUSPENDIDO_OK);
    } else {
        log_error(logger, "## Proceso PID: %d no se pudo suspender", pid);
        resp = crear_paquete(PROCESO_SUSPENDIDO_ERROR);
    }

    adherir_buffer(resp, 0);
    enviar_paquete(resp, socket_cliente);
}

void handle_des_suspender_proceso(int socket_cliente, t_buffer* buffer, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    
    bool ok = des_suspender_proceso(pid, logger);
    
    t_paquete* resp;
    if (ok) {
        log_info(logger, "## Proceso PID: %d Des-suspendido", pid);
        resp = crear_paquete(PROCESO_DES_SUSPENDIDO_OK);
    } else {
        log_info(logger, "## Proceso PID: %d no se pudo des-suspender por fragmentación. Requiere compactar.", pid);
        resp = crear_paquete(ERROR_DES_SUSPENSION_COMPACTAR);
    }
    
    adherir_buffer(resp, 0);
    enviar_paquete(resp, socket_cliente);
}

void handle_finalizar_proceso(int socket_cliente, t_buffer* buffer, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    t_contexto_ejecucion* ctx = obtener_contexto(pid);

    if (ctx != NULL) {
      
        liberar_swap_de_proceso(pid, logger);

        for (int i = 0; i < list_size(ctx->tabla_segmentos->segmentos); i++) {
            t_segmento* seg = list_get(ctx->tabla_segmentos->segmentos, i);

            if (seg->limite > seg->base) {
                agregar_hueco_libre(seg->base, seg->limite);
            }
        }

        eliminar_contexto(pid);
        eliminar_instrucciones(pid);

        log_info(logger,
                 "## PID: %d - Proceso Finalizado. Estructuras, memoria y SWAP liberados.",
                 pid);
    } else {
        log_warning(logger,
                    "Se pidió finalizar PID %d pero no existe contexto en Kernel Memory",
                    pid);
    }

    t_paquete* resp = crear_paquete(PROCESO_FINALIZADO_OK);
    adherir_buffer(resp, 0);
    enviar_paquete(resp, socket_cliente);
}