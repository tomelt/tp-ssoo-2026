#include "segmentacion.h"

t_list* huecos_libres;
pthread_mutex_t mutex_huecos = PTHREAD_MUTEX_INITIALIZER;

void iniciar_segmentacion() {
    huecos_libres = list_create();
}

void agregar_hueco_libre(uint32_t base, uint32_t limite) {
    t_hueco* h = malloc(sizeof(t_hueco));
    h->base = base;
    h->limite = limite;
    
    pthread_mutex_lock(&mutex_huecos);
    list_add(huecos_libres, h);
    consolidar_huecos();
    pthread_mutex_unlock(&mutex_huecos);
}

static bool comparar_por_base(void* a, void* b) {
    return ((t_hueco*)a)->base < ((t_hueco*)b)->base;
}

void consolidar_huecos() {
    list_sort(huecos_libres, comparar_por_base);
    
    for (int i = 0; i < list_size(huecos_libres) - 1; i++) {
        t_hueco* actual = list_get(huecos_libres, i);
        t_hueco* siguiente = list_get(huecos_libres, i + 1);
        
        if (actual->limite == siguiente->base) {
            actual->limite = siguiente->limite;
            list_remove(huecos_libres, i + 1);
            free(siguiente);
            i--; 
        }
    }
}

static t_hueco* buscar_hueco(uint32_t tamanio_requerido) {
    t_hueco* hueco_elegido = NULL;
    int max_diff = -1;
    int min_diff = 9999999;

    for (int i = 0; i < list_size(huecos_libres); i++) {
        t_hueco* h = list_get(huecos_libres, i);
        int tam_hueco = h->limite - h->base;

        if (tam_hueco >= tamanio_requerido) {
            if (strcmp(valoresMemory.allocationStrategy, "BEST") == 0) {
                if (tam_hueco < min_diff) {
                    min_diff = tam_hueco;
                    hueco_elegido = h;
                }
            } else { 
                if (tam_hueco > max_diff) {
                    max_diff = tam_hueco;
                    hueco_elegido = h;
                }
            }
        }
    }
    return hueco_elegido;
}

bool asignar_hueco(uint32_t tamanio, uint32_t* base_asignada) {
    pthread_mutex_lock(&mutex_huecos);
    t_hueco* h = buscar_hueco(tamanio);
    if (h == NULL) { pthread_mutex_unlock(&mutex_huecos); return false; }
    *base_asignada = h->base;
    h->base += tamanio;
    if (h->base == h->limite) { list_remove_element(huecos_libres, h); free(h); }
    pthread_mutex_unlock(&mutex_huecos);
    return true;
}

uint32_t espacio_libre_total() {
    uint32_t total = 0;
    
    pthread_mutex_lock(&mutex_huecos);
    for (int i = 0; i < list_size(huecos_libres); i++) {
        t_hueco* h = list_get(huecos_libres, i);
        total += (h->limite - h->base);
    }
    pthread_mutex_unlock(&mutex_huecos);

    return total;
}

static bool comparar_segmentos_por_base(void* a, void* b) {
    return ((t_segmento*)a)->base < ((t_segmento*)b)->base;
}

void ejecutar_compactacion(t_log* logger) {
    log_info(logger, "## Inicio de compactación");
    usleep(valoresMemory.compactionDelay * 1000); 
    
    t_list* todos_los_contextos = obtener_todos_los_contextos();
    t_list* todos_los_segmentos = list_create();
    
    for (int i = 0; i < list_size(todos_los_contextos); i++) {
        t_contexto_ejecucion* ctx = list_get(todos_los_contextos, i);
        for (int j = 0; j < list_size(ctx->tabla_segmentos->segmentos); j++) {
            t_segmento* seg = list_get(ctx->tabla_segmentos->segmentos, j);
            if (seg->limite > seg->base) {
                list_add(todos_los_segmentos, seg);
            }
        }
    }
    
    list_sort(todos_los_segmentos, comparar_segmentos_por_base);
    
    void* buffer_memoria = malloc(tamanio_total_memoria);
    uint32_t offset_escritura = 0;
    
    for (int i = 0; i < list_size(todos_los_segmentos); i++) {
        t_segmento* seg = list_get(todos_los_segmentos, i);
        uint32_t tam_seg = seg->limite - seg->base;
        
        rw_fisica(seg->base, tam_seg, (char*)buffer_memoria + offset_escritura, false, logger);
        
        seg->base = offset_escritura;
        seg->limite = seg->base + tam_seg;
        
        offset_escritura += tam_seg;
    }
    
    if (offset_escritura > 0) {
        rw_fisica(0, offset_escritura, buffer_memoria, true, logger);
    }
    free(buffer_memoria);
    list_destroy(todos_los_segmentos);
    
    pthread_mutex_lock(&mutex_huecos);
    list_clean_and_destroy_elements(huecos_libres, free);
    if (offset_escritura < tamanio_total_memoria) {
        t_hueco* h = malloc(sizeof(t_hueco));
        h->base = offset_escritura;
        h->limite = tamanio_total_memoria;
        list_add(huecos_libres, h);
    }
    pthread_mutex_unlock(&mutex_huecos);
    
    log_info(logger, "## Fin de compactación");
}