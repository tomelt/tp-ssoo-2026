#include "memoriaPrincipal.h"

extern configValor valoresMemory;

int socket_kernel_scheduler = -1;

t_list* huecos_libres;
t_list* memory_sticks;
uint32_t tamanio_memoria_total;
pthread_mutex_t mutex_memoria;

void iniciar_memoria_principal(void) {
    huecos_libres = list_create();
    memory_sticks = list_create();
    tamanio_memoria_total = 0;
    pthread_mutex_init(&mutex_memoria, NULL);
}

void registrar_memory_stick(int socket, uint32_t tamanio) {
    pthread_mutex_lock(&mutex_memoria);

    t_memory_stick* stick = malloc(sizeof(t_memory_stick));
    stick->socket = socket;
    stick->base = tamanio_memoria_total;
    stick->tamanio = tamanio;

    list_add(memory_sticks, stick);

    t_hueco* hueco = malloc(sizeof(t_hueco));
    hueco->base = tamanio_memoria_total;
    hueco->tamanio = tamanio;

    list_add(huecos_libres, hueco);

    tamanio_memoria_total += tamanio;

    consolidar_huecos();

    pthread_mutex_unlock(&mutex_memoria);
}

bool hay_espacio_total(uint32_t tamanio) {
    uint32_t total = 0;

    for(int i = 0; i < list_size(huecos_libres); i++) {
        t_hueco* hueco = list_get(huecos_libres, i);
        total += hueco->tamanio;
    }

    return total >= tamanio;
}

t_hueco* buscar_hueco_best_fit(uint32_t tamanio) {
    t_hueco* mejor = NULL;

    for(int i = 0; i < list_size(huecos_libres); i++) {
        t_hueco* hueco = list_get(huecos_libres, i);

        if(hueco->tamanio >= tamanio) {
            if(mejor == NULL || hueco->tamanio < mejor->tamanio) {
                mejor = hueco;
            }
        }
    }

    return mejor;
}

t_hueco* buscar_hueco_worst_fit(uint32_t tamanio) {
    t_hueco* peor = NULL;

    for(int i = 0; i < list_size(huecos_libres); i++) {
        t_hueco* hueco = list_get(huecos_libres, i);

        if(hueco->tamanio >= tamanio) {
            if(peor == NULL || hueco->tamanio > peor->tamanio) {
                peor = hueco;
            }
        }
    }

    return peor;
}

void ocupar_hueco(t_hueco* hueco, uint32_t tamanio) {
    hueco->base += tamanio;
    hueco->tamanio -= tamanio;

    if(hueco->tamanio == 0) {
        list_remove_element(huecos_libres, hueco);
        free(hueco);
    }
}

void liberar_hueco(uint32_t base, uint32_t tamanio) {
    t_hueco* hueco = malloc(sizeof(t_hueco));
    hueco->base = base;
    hueco->tamanio = tamanio;

    list_add(huecos_libres, hueco);
    consolidar_huecos();
}

bool comparar_huecos_por_base(void* a, void* b) {
    t_hueco* h1 = a;
    t_hueco* h2 = b;

    return h1->base < h2->base;
}

void consolidar_huecos(void) {
    list_sort(huecos_libres, comparar_huecos_por_base);

    for(int i = 0; i < list_size(huecos_libres) - 1; i++) {
        t_hueco* actual = list_get(huecos_libres, i);
        t_hueco* siguiente = list_get(huecos_libres, i + 1);

        if(actual->base + actual->tamanio == siguiente->base) {
            actual->tamanio += siguiente->tamanio;
            list_remove(huecos_libres, i + 1);
            free(siguiente);
            i--;
        }
    }
}

t_resultado_segmento crear_segmento_memoria(uint32_t pid, uint32_t id_segmento, uint32_t tamanio, t_log* logger) {
    if(existe_segmento(pid, id_segmento)) {
        return RESULTADO_SEGMENTO_ERROR;
    }
    
    if(tamanio > valoresMemory.segmentMaxSize) {
        return RESULTADO_SEGMENTO_ERROR;;
    }

    if(!hay_espacio_total(tamanio)){
        return RESULTADO_SEGMENTO_SIN_MEMORIA;
    }

    pthread_mutex_lock(&mutex_memoria);

    t_hueco* hueco = NULL;

    if(strcmp(valoresMemory.allocationStrategy, "BEST") == 0) {
        hueco = buscar_hueco_best_fit(tamanio);
    } else {
        hueco = buscar_hueco_worst_fit(tamanio);
    }

    if(hueco == NULL) {
        pthread_mutex_unlock(&mutex_memoria);
        solicitar_compactacion();
        return RESULTADO_SEGMENTO_NECESITA_COMPACTACION;
    }

    uint32_t base_asignada = hueco->base;

    ocupar_hueco(hueco, tamanio);

    pthread_mutex_unlock(&mutex_memoria);

    t_contexto_ejecucion* ctx = obtener_contexto(pid);

    if(ctx == NULL) {
        liberar_hueco(base_asignada, tamanio);
        return RESULTADO_SEGMENTO_ERROR;
    }

    t_segmento* segmento = malloc(sizeof(t_segmento));
    segmento->id = id_segmento;
    segmento->base = base_asignada;
    segmento->limite = tamanio;

    list_add(ctx->tabla_segmentos->segmentos, segmento);

    log_info(
        logger,
        "## PID: %d - Segmento Creado %d - Tamaño: %d",
        pid,
        id_segmento,
        tamanio
    );

    return RESULTADO_SEGMENTO_OK;
}

bool eliminar_segmento_memoria(uint32_t pid, uint32_t id_segmento) {
    t_contexto_ejecucion* ctx = obtener_contexto(pid);

    if(ctx == NULL) {
        return false;
    }

    for(int i = 0; i < list_size(ctx->tabla_segmentos->segmentos); i++) {
        t_segmento* segmento = list_get(ctx->tabla_segmentos->segmentos, i);

        if(segmento->id == id_segmento) {
            list_remove(ctx->tabla_segmentos->segmentos, i);
            liberar_hueco(segmento->base, segmento->limite);
            free(segmento);
            return true;
        }
    }

    return false;
}

t_memory_stick* buscar_stick_por_direccion(uint32_t direccion_fisica) {
    for(int i = 0; i < list_size(memory_sticks); i++) {
        t_memory_stick* stick = list_get(memory_sticks, i);

        if(direccion_fisica >= stick->base &&
           direccion_fisica < stick->base + stick->tamanio) {
            return stick;
        }
    }

    return NULL;
}

bool leer_memoria_usuario(uint32_t pid, uint32_t direccion_fisica, uint32_t tamanio, int socket_cliente, t_log* logger) {
    log_info(logger,
        "## PID: %d - Lectura - Dir. Física: %d - Tamaño: %d",
        pid, direccion_fisica, tamanio
    );

    char* datos_finales = malloc(tamanio);

    uint32_t bytes_restantes = tamanio;
    uint32_t direccion_actual = direccion_fisica;
    uint32_t offset_datos = 0;

    while(bytes_restantes > 0) {
        t_memory_stick* stick = buscar_stick_por_direccion(direccion_actual);

        if(stick == NULL) {
            free(datos_finales);
            return false;
        }

        uint32_t disponible = bytes_disponibles_en_stick(stick, direccion_actual);
        uint32_t bytes_a_leer = bytes_restantes < disponible ? bytes_restantes : disponible;
        uint32_t offset_stick = direccion_actual - stick->base;

        t_paquete* pedido = crear_paquete(LEER_STICK);
        adherir_buffer(pedido, sizeof(uint32_t) * 2);

        buffer_agregar_uint32(pedido->buffer, offset_stick);
        buffer_agregar_uint32(pedido->buffer, bytes_a_leer);

        enviar_paquete(pedido, stick->socket);

        t_paquete* respuesta = recibir_paquete(stick->socket);

        if(respuesta == NULL || respuesta->opcode != LECTURA_STICK_OK) {
            if(respuesta != NULL) eliminar_paquete(respuesta);
            free(datos_finales);
            return false;
        }

        char* datos = malloc(bytes_a_leer);
        leer_de_buffer(respuesta->buffer, datos, bytes_a_leer);

        memcpy(datos_finales + offset_datos, datos, bytes_a_leer);

        free(datos);
        eliminar_paquete(respuesta);

        bytes_restantes -= bytes_a_leer;
        direccion_actual += bytes_a_leer;
        offset_datos += bytes_a_leer;
    }

    t_paquete* resp_cliente = crear_paquete(LECTURA_OK);
    adherir_buffer(resp_cliente, sizeof(uint32_t) + tamanio);
    buffer_agregar_uint32(resp_cliente->buffer, tamanio);
    agregar_a_buffer(resp_cliente->buffer, datos_finales, tamanio);

    enviar_paquete(resp_cliente, socket_cliente);

    free(datos_finales);

    return true;
}

bool escribir_memoria_usuario(uint32_t pid, uint32_t direccion_fisica, uint32_t tamanio, void* datos, t_log* logger) {
    log_info(logger,
        "## PID: %d - Escritura - Dir. Física: %d - Tamaño: %d",
        pid, direccion_fisica, tamanio
    );

    uint32_t bytes_restantes = tamanio;
    uint32_t direccion_actual = direccion_fisica;
    uint32_t offset_datos = 0;

    while(bytes_restantes > 0) {
        t_memory_stick* stick = buscar_stick_por_direccion(direccion_actual);

        if(stick == NULL) {
            return false;
        }

        uint32_t disponible = bytes_disponibles_en_stick(stick, direccion_actual);
        uint32_t bytes_a_escribir = bytes_restantes < disponible ? bytes_restantes : disponible;
        uint32_t offset_stick = direccion_actual - stick->base;

        t_paquete* pedido = crear_paquete(ESCRIBIR_STICK);
        adherir_buffer(pedido, sizeof(uint32_t) * 2 + bytes_a_escribir);
        buffer_agregar_uint32(pedido->buffer, offset_stick);
        buffer_agregar_uint32(pedido->buffer, bytes_a_escribir);
        agregar_a_buffer(pedido->buffer, (char*)datos + offset_datos, bytes_a_escribir);

        enviar_paquete(pedido, stick->socket);

        t_paquete* respuesta = recibir_paquete(stick->socket);

        if(respuesta == NULL || respuesta->opcode != ESCRITURA_STICK_OK) {
            if(respuesta != NULL) eliminar_paquete(respuesta);
            return false;
        }

        eliminar_paquete(respuesta);

        bytes_restantes -= bytes_a_escribir;
        direccion_actual += bytes_a_escribir;
        offset_datos += bytes_a_escribir;
    }

    return true;
}

uint32_t obtener_memoria_libre_total(void) {
    uint32_t total = 0;

    pthread_mutex_lock(&mutex_memoria);

    for(int i = 0; i < list_size(huecos_libres); i++) {
        t_hueco* hueco = list_get(huecos_libres, i);
        total += hueco->tamanio;
    }

    pthread_mutex_unlock(&mutex_memoria);

    return total;
}

uint32_t bytes_disponibles_en_stick(t_memory_stick* stick, uint32_t direccion_fisica) {
    return (stick->base + stick->tamanio) - direccion_fisica;
}

bool existe_segmento(uint32_t pid, uint32_t id_segmento) {
    t_contexto_ejecucion* ctx = obtener_contexto(pid);

    if(ctx == NULL) return false;

    for(int i = 0; i < list_size(ctx->tabla_segmentos->segmentos); i++) {
        t_segmento* segmento = list_get(ctx->tabla_segmentos->segmentos, i);

        if(segmento->id == id_segmento) {
            return true;
        }
    }

    return false;
}

void set_socket_kernel_scheduler(int socket) {
    socket_kernel_scheduler = socket;
}

void notificar_nueva_memoria(void) {
    if(socket_kernel_scheduler == -1) return;

    t_paquete* paquete = crear_paquete(NUEVA_MEMORIA_DISPONIBLE);
    adherir_buffer(paquete, 0);
    enviar_paquete(paquete, socket_kernel_scheduler);
    eliminar_paquete(paquete);
}

bool es_socket_memory_stick(int socket) {
    for(int i = 0; i < list_size(memory_sticks); i++) {
        t_memory_stick* stick = list_get(memory_sticks, i);

        if(stick->socket == socket) {
            return true;
        }
    }

    return false;
}

void notificar_memoria_corrupta(void) {
    if(socket_kernel_scheduler == -1) return;

    t_paquete* paquete = crear_paquete(MEMORIA_CORRUPTA);
    adherir_buffer(paquete, 0);
    enviar_paquete(paquete, socket_kernel_scheduler);
    eliminar_paquete(paquete);
}

void solicitar_compactacion(void) {
    if(socket_kernel_scheduler == -1) return;

    t_paquete* paquete = crear_paquete(INICIAR_COMPACTACION);
    adherir_buffer(paquete, 0);
    enviar_paquete(paquete, socket_kernel_scheduler);
    eliminar_paquete(paquete);
}

void compactar_memoria(t_log* logger) {
    log_info(logger, "## Inicio de compactación");

    uint32_t base_actual = 0;
    t_list* todos = obtener_todos_los_contextos();

    pthread_mutex_lock(&mutex_memoria);

    for(int i = 0; i < list_size(todos); i++) {
        t_contexto_ejecucion* ctx = list_get(todos, i);

        for(int j = 0; j < list_size(ctx->tabla_segmentos->segmentos); j++) {
            t_segmento* segmento = list_get(ctx->tabla_segmentos->segmentos, j);

            if(segmento->base != base_actual) {
                void* datos = malloc(segmento->limite);

                bool leido = leer_bytes_memoria(segmento->base, segmento->limite, datos);
                bool escrito = false;

                if(leido) {
                    escrito = escribir_bytes_memoria(base_actual, segmento->limite, datos);
                }

                free(datos);

                if(!leido || !escrito) {
                    pthread_mutex_unlock(&mutex_memoria);
                    log_error(logger, "Error durante compactación");
                    return;
                }
            }

            segmento->base = base_actual;
            base_actual += segmento->limite;
        }
    }

    list_clean_and_destroy_elements(huecos_libres, free);

    if(base_actual < tamanio_memoria_total) {
        t_hueco* hueco = malloc(sizeof(t_hueco));
        hueco->base = base_actual;
        hueco->tamanio = tamanio_memoria_total - base_actual;
        list_add(huecos_libres, hueco);
    }

    pthread_mutex_unlock(&mutex_memoria);

    usleep(valoresMemory.compactionDelay * 1000);

    log_info(logger, "## Fin de compactación");

    if(socket_kernel_scheduler != -1) {
        t_paquete* paquete = crear_paquete(COMPACTACION_FINALIZADA);
        adherir_buffer(paquete, 0);
        enviar_paquete(paquete, socket_kernel_scheduler);
        eliminar_paquete(paquete);
    }
}

bool leer_bytes_memoria(uint32_t direccion_fisica, uint32_t tamanio, void* destino) {
    uint32_t bytes_restantes = tamanio;
    uint32_t direccion_actual = direccion_fisica;
    uint32_t offset_destino = 0;

    while(bytes_restantes > 0) {
        t_memory_stick* stick = buscar_stick_por_direccion(direccion_actual);

        if(stick == NULL) return false;

        uint32_t disponible = bytes_disponibles_en_stick(stick, direccion_actual);
        uint32_t bytes_a_leer = bytes_restantes < disponible ? bytes_restantes : disponible;
        uint32_t offset_stick = direccion_actual - stick->base;

        t_paquete* pedido = crear_paquete(LEER_STICK);
        adherir_buffer(pedido, sizeof(uint32_t) * 2);
        buffer_agregar_uint32(pedido->buffer, offset_stick);
        buffer_agregar_uint32(pedido->buffer, bytes_a_leer);

        enviar_paquete(pedido, stick->socket);

        t_paquete* respuesta = recibir_paquete(stick->socket);

        if(respuesta == NULL || respuesta->opcode != LECTURA_STICK_OK) {
            if(respuesta != NULL) eliminar_paquete(respuesta);
            return false;
        }

        leer_de_buffer(respuesta->buffer, (char*)destino + offset_destino, bytes_a_leer);

        eliminar_paquete(respuesta);

        bytes_restantes -= bytes_a_leer;
        direccion_actual += bytes_a_leer;
        offset_destino += bytes_a_leer;
    }

    return true;
}

bool escribir_bytes_memoria(uint32_t direccion_fisica, uint32_t tamanio, void* origen) {
    uint32_t bytes_restantes = tamanio;
    uint32_t direccion_actual = direccion_fisica;
    uint32_t offset_origen = 0;

    while(bytes_restantes > 0) {
        t_memory_stick* stick = buscar_stick_por_direccion(direccion_actual);

        if(stick == NULL) return false;

        uint32_t disponible = bytes_disponibles_en_stick(stick, direccion_actual);
        uint32_t bytes_a_escribir = bytes_restantes < disponible ? bytes_restantes : disponible;
        uint32_t offset_stick = direccion_actual - stick->base;

        t_paquete* pedido = crear_paquete(ESCRIBIR_STICK);
        adherir_buffer(pedido, sizeof(uint32_t) * 2 + bytes_a_escribir);
        buffer_agregar_uint32(pedido->buffer, offset_stick);
        buffer_agregar_uint32(pedido->buffer, bytes_a_escribir);
        agregar_a_buffer(pedido->buffer, (char*)origen + offset_origen, bytes_a_escribir);

        enviar_paquete(pedido, stick->socket);

        t_paquete* respuesta = recibir_paquete(stick->socket);

        if(respuesta == NULL || respuesta->opcode != ESCRITURA_STICK_OK) {
            if(respuesta != NULL) eliminar_paquete(respuesta);
            return false;
        }

        eliminar_paquete(respuesta);

        bytes_restantes -= bytes_a_escribir;
        direccion_actual += bytes_a_escribir;
        offset_origen += bytes_a_escribir;
    }

    return true;
}