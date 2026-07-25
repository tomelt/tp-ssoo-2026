#include "contexto.h"

t_dictionary* contextos;
t_list* lista_contextos;

pthread_mutex_t mutex_contextos = PTHREAD_MUTEX_INITIALIZER;

void iniciar_contextos() {
    contextos = dictionary_create();
    lista_contextos = list_create();
}

void crear_contexto(uint32_t pid) {

    t_contexto_ejecucion* ctx = malloc(sizeof(t_contexto_ejecucion));

    ctx->pid = pid;

    memset(&(ctx->registros), 0, sizeof(t_registros_cpu));

    ctx->tabla_segmentos = malloc(sizeof(t_tabla_segmentos));
    ctx->tabla_segmentos->segmentos = list_create();

    char* key = string_itoa(pid);

    pthread_mutex_lock(&mutex_contextos);
    dictionary_put(contextos, key, ctx);
    list_add(lista_contextos, ctx);
    pthread_mutex_unlock(&mutex_contextos);
    
    free(key); 
}

t_contexto_ejecucion* obtener_contexto(uint32_t pid) {

    char* key = string_itoa(pid);
    pthread_mutex_lock(&mutex_contextos);
    t_contexto_ejecucion* ctx = dictionary_get(contextos, key);
    pthread_mutex_unlock(&mutex_contextos);
    
    free(key);
    return ctx;
}

void actualizar_contexto(t_contexto_ejecucion* nuevo_ctx) {

    char* key = string_itoa(nuevo_ctx->pid);
    
    pthread_mutex_lock(&mutex_contextos);
    t_contexto_ejecucion* viejo = dictionary_get(contextos, key);
    if (viejo != NULL)
        viejo->registros = nuevo_ctx->registros;
    pthread_mutex_unlock(&mutex_contextos);
    
    free(key);
}

void eliminar_contexto(uint32_t pid) {
    char* key = string_itoa(pid);
    
    pthread_mutex_lock(&mutex_contextos);
    t_contexto_ejecucion* ctx = dictionary_remove(contextos, key);
    if (ctx != NULL) {
        list_remove_element(lista_contextos, ctx);
    }
    pthread_mutex_unlock(&mutex_contextos);  
    
    free(key);
    
    if (ctx == NULL) return; 
    
    list_destroy_and_destroy_elements(
        ctx->tabla_segmentos->segmentos,
        free
    );
    free(ctx->tabla_segmentos);
    free(ctx);
}

void destruir_contextos() {

    void destruir_ctx(void* value) {
        t_contexto_ejecucion* ctx = value;

        list_destroy_and_destroy_elements(
            ctx->tabla_segmentos->segmentos,
            free
        );

        free(ctx->tabla_segmentos);
        free(ctx);
    }

    dictionary_destroy_and_destroy_elements(contextos, destruir_ctx);
}

void liberar_segmentos_de_proceso(uint32_t pid) {
    t_contexto_ejecucion* ctx = obtener_contexto(pid);

    if(ctx == NULL) return;

    for(int i = 0; i < list_size(ctx->tabla_segmentos->segmentos); i++) {
        t_segmento* segmento = list_get(ctx->tabla_segmentos->segmentos, i);

        agregar_hueco_libre(segmento->base, segmento->limite);
    }

    list_clean_and_destroy_elements(
        ctx->tabla_segmentos->segmentos,
        free
    );
}

t_list* obtener_todos_los_contextos(void) {
    return lista_contextos;
}