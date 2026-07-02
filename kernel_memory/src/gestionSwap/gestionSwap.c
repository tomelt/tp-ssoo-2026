#include "gestionSwap.h"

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

void suspender_proceso(uint32_t pid, t_log* logger) {
    t_contexto_ejecucion* ctx = obtener_contexto(pid);
    if (!ctx) return;

    for (int i = 0; i < list_size(ctx->tabla_segmentos->segmentos); i++) {
        t_segmento* seg = list_get(ctx->tabla_segmentos->segmentos, i);
        uint32_t tamanio_seg = seg->limite - seg->base;
        
        int cant_bloques = (int) ceil((double)tamanio_seg / tamanio_bloque_swap);
        
        t_list* bloques = asignar_bloques_swap(cant_bloques);
        
        char* key = string_from_format("%d-%d", pid, seg->id);
        dictionary_put(mapa_swap, key, bloques);
        free(key);

        void* buffer_seg = malloc(tamanio_seg);
        rw_fisica(seg->base, tamanio_seg, buffer_seg, false, logger); 
        
        for(int b = 0; b < list_size(bloques); b++) {
            uint32_t* num_bloque = list_get(bloques, b);
            uint32_t offset_buffer = b * tamanio_bloque_swap;
            
            uint32_t size_escribir = (offset_buffer + tamanio_bloque_swap <= tamanio_seg) ? tamanio_bloque_swap : (tamanio_seg - offset_buffer);
            
            t_paquete* paquete_swap = crear_paquete(ESCRIBIR_STICK);
            adherir_buffer(paquete_swap, sizeof(uint32_t) + size_escribir);
            buffer_agregar_uint32(paquete_swap->buffer, *num_bloque);
            agregar_a_buffer(paquete_swap->buffer, (char*)buffer_seg + offset_buffer, size_escribir);
            
            enviar_paquete(paquete_swap, socket_swap);
            t_paquete* resp_swap = recibir_paquete(socket_swap);
            eliminar_paquete(resp_swap); 
        }
        free(buffer_seg);
        
        
        agregar_hueco_libre(seg->base, seg->limite);
        
        seg->base = 0;
        seg->limite = 0;
    }
}

bool des_suspender_proceso(uint32_t pid, t_log* logger) {
    t_contexto_ejecucion* ctx = obtener_contexto(pid);
    if (!ctx) return false;

    t_list* respaldos_huecos = list_create();
    bool requiere_compactar = false;

    for (int i = 0; i < list_size(ctx->tabla_segmentos->segmentos); i++) {
        t_segmento* seg = list_get(ctx->tabla_segmentos->segmentos, i);
        
        char* key = string_from_format("%d-%d", pid, seg->id);
        t_list* bloques = dictionary_get(mapa_swap, key);
        free(key);
        
        uint32_t tamanio_seg = list_size(bloques) * tamanio_bloque_swap;
        t_hueco* hueco = buscar_hueco(tamanio_seg);
        
        if (hueco == NULL) {
            requiere_compactar = true;
            break; 
        } else {
            list_add(respaldos_huecos, hueco);
        }
    }

    if (requiere_compactar) {
        list_destroy(respaldos_huecos);
        return false; 
    }

    for (int i = 0; i < list_size(ctx->tabla_segmentos->segmentos); i++) {
        t_segmento* seg = list_get(ctx->tabla_segmentos->segmentos, i);
        
        char* key = string_from_format("%d-%d", pid, seg->id);
        t_list* bloques = dictionary_remove(mapa_swap, key); 
        free(key);
        
        uint32_t tamanio_seg = list_size(bloques) * tamanio_bloque_swap;
        
        t_hueco* hueco = buscar_hueco(tamanio_seg);
        
        seg->base = hueco->base;
        seg->limite = hueco->base + tamanio_seg;
        
        hueco->base += tamanio_seg;
        if (hueco->base == hueco->limite) {
            list_remove_element(huecos_libres, hueco);
            free(hueco);
        }


        void* buffer_seg = malloc(tamanio_seg);
        rw_fisica(seg->base, tamanio_seg, buffer_seg, false, logger); 
        
        for(int b = 0; b < list_size(bloques); b++) {
            uint32_t* num_bloque = list_get(bloques, b);
            uint32_t offset_buffer = b * tamanio_bloque_swap;
            
            uint32_t size_escribir = (offset_buffer + tamanio_bloque_swap <= tamanio_seg) ? tamanio_bloque_swap : (tamanio_seg - offset_buffer);
            
            t_paquete* paquete_swap = crear_paquete(ESCRIBIR_STICK);
            adherir_buffer(paquete_swap, sizeof(uint32_t) + size_escribir);
            buffer_agregar_uint32(paquete_swap->buffer, *num_bloque);
            agregar_a_buffer(paquete_swap->buffer, (char*)buffer_seg + offset_buffer, size_escribir);
            
            enviar_paquete(paquete_swap, socket_swap);
            t_paquete* resp_swap = recibir_paquete(socket_swap);
            eliminar_paquete(resp_swap); 
        }
        free(buffer_seg);

        liberar_bloques_swap(bloques);
    }
    
    list_destroy(respaldos_huecos);
    return true;
}