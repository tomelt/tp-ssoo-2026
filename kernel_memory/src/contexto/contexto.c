#include "contexto.h"

t_dictionary* contextos;

void iniciar_contextos() {
    contextos = dictionary_create();
}

void crear_contexto(uint32_t pid) {

    t_contexto_ejecucion* ctx = malloc(sizeof(t_contexto_ejecucion));

    ctx->pid = pid;

    // inicializar registros en 0
    memset(&(ctx->registros), 0, sizeof(t_registros_cpu));

    // crear tabla de segmentos vacía
    ctx->tabla_segmentos = malloc(sizeof(t_tabla_segmentos));
    ctx->tabla_segmentos->segmentos = list_create();

    char* key = string_itoa(pid);

    dictionary_put(contextos, key, ctx);
}

// ------------------ OBTENER CONTEXTO ------------------

t_contexto_ejecucion* obtener_contexto(uint32_t pid) {

    char key[20];
    //generar_key_temp(pid, key);

    return dictionary_get(contextos, key);
}

// ------------------ ACTUALIZAR CONTEXTO ------------------

void actualizar_contexto(t_contexto_ejecucion* nuevo_ctx) {

    char key[20];
    //generar_key_temp(nuevo_ctx->pid, key);

    t_contexto_ejecucion* viejo = dictionary_get(contextos, key);

    if (viejo == NULL) return;

    // copiar registros
    viejo->registros = nuevo_ctx->registros;

    // (tabla de segmentos se manejará más adelante)
}

// ------------------ ELIMINAR CONTEXTO ------------------

void eliminar_contexto(uint32_t pid) {

    char key[20];
    //generar_key_temp(pid, key);

    t_contexto_ejecucion* ctx = dictionary_remove(contextos, key);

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