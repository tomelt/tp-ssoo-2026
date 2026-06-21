#include "handlersMemoria.h"

#define MEMORIA_LIBRE_FAKE 4096

void handle_crear_proceso(t_buffer* buffer, int socket_cliente, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    uint32_t longitud = buffer_leer_uint32(buffer);
    char* path = buffer_leer_string(buffer, longitud);

    crear_contexto(pid);
    crear_proceso(pid, path);
    
    log_info(logger, "## PID: %d - Proceso Creado", pid);
    
    free(path);

    t_paquete* resp = crear_paquete(PROCESO_CREADO_OK);
    adherir_buffer(resp, 0);
    enviar_paquete(resp, socket_cliente);
}

void handle_pedir_instruccion(int socket_cliente, t_buffer* buffer, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    uint32_t pc = buffer_leer_uint32(buffer);
    char* instruccion = obtener_instruccion(pid, pc);

    char* a_enviar = (instruccion == NULL) ? "EXIT" : instruccion;

    log_info(logger,"## PID: %d - Obtener instrucción: %d - Instrucción: %s",pid,pc,a_enviar);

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
    buffer_agregar_uint32(resp->buffer, obtener_memoria_libre_total());
    enviar_paquete(resp, socket_cliente);
}

/*
void handle_lectura_mock(int socket_cliente, t_buffer* buffer) {
    buffer_leer_uint32(buffer); // pid (no usado por ahora)
    buffer_leer_uint32(buffer); // direccion logica (no usada por ahora)
    uint32_t tamanio = buffer_leer_uint32(buffer);

    t_paquete* resp = crear_paquete(LECTURA_OK);
    adherir_buffer(resp, tamanio);
    if (tamanio > 0) {
        memset(resp->buffer->stream, 0, tamanio);
    }
    enviar_paquete(resp, socket_cliente);
}*/

void handle_escritura_mock(int socket_cliente) {
    t_paquete* resp = crear_paquete(ESCRITURA_OK);
    adherir_buffer(resp, 0);
    enviar_paquete(resp, socket_cliente);
}

void handle_crear_segmento(t_buffer* buffer, int socket_cliente, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    uint32_t id_segmento = buffer_leer_uint32(buffer);
    uint32_t tamanio = buffer_leer_uint32(buffer);

    t_resultado_segmento resultado = crear_segmento_memoria(pid, id_segmento, tamanio, logger);

    t_opcode respuesta;

    switch(resultado) {
        case RESULTADO_SEGMENTO_OK:
            respuesta = SEGMENTO_CREADO_OK;
            break;
        case RESULTADO_SEGMENTO_SIN_MEMORIA:
            respuesta = SEGMENTO_SIN_MEMORIA;
            break;
        case RESULTADO_SEGMENTO_NECESITA_COMPACTACION:
            respuesta = SEGMENTO_NECESITA_COMPACTACION;
            break;
        default:
            respuesta = SEGMENTO_ERROR;
            break;
    }

    t_paquete* resp = crear_paquete(respuesta);
    adherir_buffer(resp, 0);
    enviar_paquete(resp, socket_cliente);
}

void handle_eliminar_segmento(t_buffer* buffer, int socket_cliente) {
    uint32_t pid = buffer_leer_uint32(buffer);
    uint32_t id_segmento = buffer_leer_uint32(buffer);
    bool ok = eliminar_segmento_memoria(pid, id_segmento);
    t_paquete* resp = crear_paquete(ok ? SEGMENTO_ELIMINADO_OK : SEGMENTO_ERROR);
    adherir_buffer(resp, 0);
    enviar_paquete(resp, socket_cliente);
}

void handle_leer_memoria(int socket_cliente, t_buffer* buffer, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    uint32_t direccion_fisica = buffer_leer_uint32(buffer);
    uint32_t tamanio = buffer_leer_uint32(buffer);

    bool ok = leer_memoria_usuario(pid, direccion_fisica, tamanio, socket_cliente, logger);

    if(!ok) {
        t_paquete* resp = crear_paquete(LECTURA_ERROR);
        adherir_buffer(resp, 0);   // ← AGREGAR ESTO TAMBIÉN
        enviar_paquete(resp, socket_cliente);
    }
}

void handle_escribir_memoria(int socket_cliente, t_buffer* buffer, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    uint32_t direccion_fisica = buffer_leer_uint32(buffer);
    uint32_t tamanio = buffer_leer_uint32(buffer);

    void* datos = malloc(tamanio);
    leer_de_buffer(buffer, datos, tamanio);

    bool ok = escribir_memoria_usuario(pid, direccion_fisica, tamanio, datos, logger);

    free(datos);

    t_paquete* resp = crear_paquete(ok ? ESCRITURA_OK : ESCRITURA_ERROR);
    adherir_buffer(resp, 0);   // ← ESTO FALTABA
    enviar_paquete(resp, socket_cliente);
}

void handle_finalizar_proceso(t_buffer* buffer, int socket_cliente) {
    uint32_t pid = buffer_leer_uint32(buffer);

    liberar_segmentos_de_proceso(pid);
    eliminar_contexto(pid);
    eliminar_instrucciones(pid);

    t_paquete* resp = crear_paquete(PROCESO_FINALIZADO_OK);
    adherir_buffer(resp, 0);
    enviar_paquete(resp, socket_cliente);
}

void handle_cpus_desalojadas(t_log* logger) {
    compactar_memoria(logger);
}