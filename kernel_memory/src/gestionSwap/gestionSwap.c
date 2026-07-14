#include "gestionSwap.h"

typedef struct {
    t_list* bloques;
    uint32_t tamanio_original;
} t_segmento_swap;

static t_list* asignar_bloques_swap(int cantidad) {
    t_list* bloques_asignados = list_create();
    int bloques_encontrados = 0;
    
    for (int i = 0; i < bitarray_get_max_bit(bitmap_swap) && bloques_encontrados < cantidad; i++) {
        if (!bitarray_test_bit(bitmap_swap, i)) { 
            bitarray_set_bit(bitmap_swap, i);     
            
            uint32_t* num_bloque = malloc(sizeof(uint32_t));
            *num_bloque = i;
            list_add(bloques_asignados, num_bloque);
            
            bloques_encontrados++;
        }
    }
    return bloques_asignados;
}

static void liberar_bloques_swap(t_list* bloques) {
    for (int i = 0; i < list_size(bloques); i++) {
        uint32_t* num_bloque = list_get(bloques, i);
        bitarray_clean_bit(bitmap_swap, *num_bloque);
        free(num_bloque);
    }
    list_destroy(bloques);
}

static void liberar_info_segmento_swap(t_segmento_swap* info) {
    if (info == NULL) {
        return;
    }

    if (info->bloques != NULL) {
        liberar_bloques_swap(info->bloques);
    }

    free(info);
}

bool suspender_proceso(uint32_t pid, t_log* logger) {
    t_contexto_ejecucion* ctx = obtener_contexto(pid);

    if (ctx == NULL) {
        log_error(logger, "No existe contexto para suspender PID %d", pid);
        return false;
    }

    if (socket_swap < 0 || bitmap_swap == NULL || tamanio_bloque_swap == 0) {
        log_error(logger, "No se puede suspender PID %d porque SWAP no está inicializado", pid);
        return false;
    }

    int bloques_necesarios_totales = 0;

    for (int i = 0; i < list_size(ctx->tabla_segmentos->segmentos); i++) {
        t_segmento* seg = list_get(ctx->tabla_segmentos->segmentos, i);

        uint32_t tamanio_seg = seg->limite - seg->base;

        if (tamanio_seg == 0) {
            continue;
        }

        bloques_necesarios_totales += (int) ceil((double) tamanio_seg / tamanio_bloque_swap);
    }

    int bloques_libres = 0;

    for (int i = 0; i < bitarray_get_max_bit(bitmap_swap); i++) {
        if (!bitarray_test_bit(bitmap_swap, i)) {
            bloques_libres++;
        }
    }

    if (bloques_libres < bloques_necesarios_totales) {
        log_error(logger,
                  "No hay bloques suficientes en SWAP para suspender PID %d. Necesarios: %d - Libres: %d",
                  pid,
                  bloques_necesarios_totales,
                  bloques_libres);
        return false;
    }

    
    for (int i = 0; i < list_size(ctx->tabla_segmentos->segmentos); i++) {
        t_segmento* seg = list_get(ctx->tabla_segmentos->segmentos, i);

        uint32_t tamanio_seg = seg->limite - seg->base;

        if (tamanio_seg == 0) {
            continue;
        }

        int cant_bloques = (int) ceil((double) tamanio_seg / tamanio_bloque_swap);

        t_list* bloques = asignar_bloques_swap(cant_bloques);

        if (list_size(bloques) < cant_bloques) {
            log_error(logger,
                      "No hay bloques suficientes en SWAP para suspender PID %d - Segmento %d",
                      pid,
                      seg->id);

            liberar_bloques_swap(bloques);
            return false;
        }

        void* buffer_seg = malloc(tamanio_seg);

        if (buffer_seg == NULL) {
            log_error(logger, "No se pudo reservar buffer para suspender PID %d", pid);
            liberar_bloques_swap(bloques);
            return false;
        }

        bool ok_lectura = rw_fisica(seg->base, tamanio_seg, buffer_seg, false, logger);

        if (!ok_lectura) {
            log_error(logger,
                      "Error leyendo memoria física al suspender PID %d - Segmento %d",
                      pid,
                      seg->id);

            free(buffer_seg);
            liberar_bloques_swap(bloques);
            return false;
        }

        for (int b = 0; b < list_size(bloques); b++) {
            uint32_t* num_bloque = list_get(bloques, b);
            uint32_t offset_buffer = b * tamanio_bloque_swap;

            uint32_t size_escribir =
                (offset_buffer + tamanio_bloque_swap <= tamanio_seg)
                    ? tamanio_bloque_swap
                    : (tamanio_seg - offset_buffer);

            t_paquete* paquete_swap = crear_paquete(ESCRIBIR_STICK);
            adherir_buffer(paquete_swap, sizeof(uint32_t) + size_escribir);

            buffer_agregar_uint32(paquete_swap->buffer, *num_bloque);
            agregar_a_buffer(paquete_swap->buffer,
                              (char*) buffer_seg + offset_buffer,
                              size_escribir);

            enviar_paquete(paquete_swap, socket_swap);

            t_paquete* resp_swap = recibir_paquete(socket_swap);

            if (resp_swap == NULL || resp_swap->opcode != ESCRITURA_STICK_OK) {
                log_error(logger,
                          "Error escribiendo bloque %d en SWAP para PID %d - Segmento %d",
                          *num_bloque,
                          pid,
                          seg->id);

                if (resp_swap != NULL) {
                    eliminar_paquete(resp_swap);
                }

                free(buffer_seg);
                liberar_bloques_swap(bloques);
                return false;
            }

            eliminar_paquete(resp_swap);
        }

        free(buffer_seg);

        t_segmento_swap* info_swap = malloc(sizeof(t_segmento_swap));

        if (info_swap == NULL) {
            log_error(logger, "No se pudo reservar metadata SWAP para PID %d", pid);
            liberar_bloques_swap(bloques);
            return false;
        }

        info_swap->bloques = bloques;
        info_swap->tamanio_original = tamanio_seg;

        char* key = string_from_format("%d-%d", pid, seg->id);
        dictionary_put(mapa_swap, key, info_swap);
        free(key);

        agregar_hueco_libre(seg->base, seg->limite);

        seg->base = 0;
        seg->limite = 0;

        log_info(logger,
                 "PID %d - Segmento %d suspendido en SWAP - Tamaño original: %d bytes",
                 pid,
                 seg->id,
                 tamanio_seg);
    }

    return true;
}

bool des_suspender_proceso(uint32_t pid, t_log* logger) {
    t_contexto_ejecucion* ctx = obtener_contexto(pid);

    if (ctx == NULL) {
        log_error(logger, "No existe contexto para des-suspender PID %d", pid);
        return false;
    }

    int cantidad = list_size(ctx->tabla_segmentos->segmentos);

    if (cantidad == 0) {
        return true;
    }

    void** buffers = calloc(cantidad, sizeof(void*));
    uint32_t* bases = calloc(cantidad, sizeof(uint32_t));
    uint32_t* tamanios = calloc(cantidad, sizeof(uint32_t));
    t_segmento_swap** infos = calloc(cantidad, sizeof(t_segmento_swap*));

    int reservados = 0;
    bool fallo = false;

    for (int i = 0; i < cantidad; i++) {
        t_segmento* seg = list_get(ctx->tabla_segmentos->segmentos, i);

        char* key = string_from_format("%d-%d", pid, seg->id);
        t_segmento_swap* info_swap = dictionary_get(mapa_swap, key);
        free(key);

        if (info_swap == NULL) {
            log_error(logger, "No hay metadata de SWAP para PID %d - Segmento %d", pid, seg->id);
            fallo = true;
            break;
        }

        uint32_t tamanio_seg = info_swap->tamanio_original;
        t_hueco* hueco = buscar_hueco(tamanio_seg);

        if (hueco == NULL) {
            log_info(logger,
                     "No hay hueco contiguo para des-suspender PID %d - Segmento %d - Tamaño: %d",
                     pid, seg->id, tamanio_seg);
            fallo = true;
            break;
        }

        uint32_t nueva_base = hueco->base;
        hueco->base += tamanio_seg;

        if (hueco->base == hueco->limite) {
            list_remove_element(huecos_libres, hueco);
            free(hueco);
        }

        bases[i] = nueva_base;
        tamanios[i] = tamanio_seg;
        infos[i] = info_swap;
        reservados = i + 1;
    }

    if (fallo) {
        for (int i = 0; i < reservados; i++) {
            agregar_hueco_libre(bases[i], bases[i] + tamanios[i]);
        }
        free(buffers); free(bases); free(tamanios); free(infos);
        return false;
    }

    for (int i = 0; i < cantidad && !fallo; i++) {
        t_segmento_swap* info_swap = infos[i];
        uint32_t tamanio_seg = tamanios[i];
        t_list* bloques = info_swap->bloques;

        void* buffer_seg = malloc(tamanio_seg);
        if (buffer_seg == NULL) {
            log_error(logger, "No se pudo reservar buffer para des-suspender PID %d", pid);
            fallo = true;
            break;
        }
        buffers[i] = buffer_seg;

        for (int b = 0; b < list_size(bloques) && !fallo; b++) {
            uint32_t* num_bloque = list_get(bloques, b);
            uint32_t offset_buffer = b * tamanio_bloque_swap;
            uint32_t size_leer =
                (offset_buffer + tamanio_bloque_swap <= tamanio_seg)
                    ? tamanio_bloque_swap
                    : (tamanio_seg - offset_buffer);

            t_paquete* paquete_swap = crear_paquete(LEER_STICK);
            adherir_buffer(paquete_swap, sizeof(uint32_t));
            buffer_agregar_uint32(paquete_swap->buffer, *num_bloque);
            enviar_paquete(paquete_swap, socket_swap);

            t_paquete* resp_swap = recibir_paquete(socket_swap);

            if (resp_swap == NULL || resp_swap->opcode != LECTURA_STICK_OK) {
                log_error(logger,
                          "Error leyendo bloque %d de SWAP para PID %d - Segmento %d",
                          *num_bloque, pid,
                          ((t_segmento*) list_get(ctx->tabla_segmentos->segmentos, i))->id);

                if (resp_swap != NULL) {
                    eliminar_paquete(resp_swap);
                }
                fallo = true;
                break;
            }

            leer_de_buffer(resp_swap->buffer, (char*) buffer_seg + offset_buffer, size_leer);
            eliminar_paquete(resp_swap);
        }
    }

    if (fallo) {
        for (int i = 0; i < cantidad; i++) {
            if (buffers[i] != NULL) free(buffers[i]);
            agregar_hueco_libre(bases[i], bases[i] + tamanios[i]);
        }
        free(buffers); free(bases); free(tamanios); free(infos);
        return false;
    }

    for (int i = 0; i < cantidad; i++) {
        t_segmento* seg = list_get(ctx->tabla_segmentos->segmentos, i);
        uint32_t tamanio_seg = tamanios[i];
        uint32_t nueva_base = bases[i];

        bool ok_escritura = rw_fisica(nueva_base, tamanio_seg, buffers[i], true, logger);
        free(buffers[i]);

        if (!ok_escritura) {
            log_error(logger,
                      "Error escribiendo memoria física al des-suspender PID %d - Segmento %d",
                      pid, seg->id);
            continue;
        }

        seg->base = nueva_base;
        seg->limite = nueva_base + tamanio_seg;

        char* key = string_from_format("%d-%d", pid, seg->id);
        t_segmento_swap* info_removida = dictionary_remove(mapa_swap, key);
        free(key);
        liberar_info_segmento_swap(info_removida);

        log_info(logger,
                 "PID %d - Segmento %d des-suspendido - Base: %d - Límite: %d - Tamaño: %d",
                 pid, seg->id, seg->base, seg->limite, tamanio_seg);
    }

    free(buffers); free(bases); free(tamanios); free(infos);
    return true;
}

void liberar_swap_de_proceso(uint32_t pid, t_log* logger)
{
    t_contexto_ejecucion* ctx = obtener_contexto(pid);

    if (ctx == NULL || ctx->tabla_segmentos == NULL) {
        return;
    }

    for (int i = 0; i < list_size(ctx->tabla_segmentos->segmentos); i++) {
        t_segmento* seg = list_get(ctx->tabla_segmentos->segmentos, i);

        char* key = string_from_format("%d-%d", pid, seg->id);
        t_segmento_swap* info_swap = dictionary_remove(mapa_swap, key);
        free(key);

        if (info_swap != NULL) {
            liberar_info_segmento_swap(info_swap);

            log_info(logger,
                     "PID %d - Segmento %d liberado de SWAP al finalizar proceso",
                     pid,
                     seg->id);
        }
    }
}