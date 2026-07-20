#include "ioFisica.h"

extern int socket_scheduler;

static bool bsod_ya_disparado = false;
static pthread_mutex_t mutex_bsod = PTHREAD_MUTEX_INITIALIZER;

void disparar_bsod(t_log* logger) {
    pthread_mutex_lock(&mutex_bsod);
    if (bsod_ya_disparado) {
        pthread_mutex_unlock(&mutex_bsod);
        return;
    }
    bsod_ya_disparado = true;
    pthread_mutex_unlock(&mutex_bsod);

    log_error(logger, "BSOD: Un Memory Stick se ha desconectado. Memoria corrupta.");

    if (socket_scheduler == -1) {
        log_error(logger,
            "No se pudo notificar MEMORIA_CORRUPTA porque Kernel Scheduler no está conectado");
        return;
    }

    t_paquete* abort_paquete = crear_paquete(MEMORIA_CORRUPTA);
    adherir_buffer(abort_paquete, 0);
    enviar_paquete(abort_paquete, socket_scheduler);
}

bool rw_fisica(uint32_t dir_fisica, uint32_t tamanio, void* buffer_datos, bool es_escritura, t_log* logger) {
    uint32_t bytes_procesados = 0;

    while (bytes_procesados < tamanio) {
        uint32_t dir_actual = dir_fisica + bytes_procesados;
        t_mem_stick* stick_destino = NULL;

        for (int i = 0; i < list_size(sticks_conectados); i++) {
            t_mem_stick* s = list_get(sticks_conectados, i);
            if (dir_actual >= s->base && dir_actual < s->limite) {
                stick_destino = s;
                break;
            }
        }

        if (stick_destino == NULL) {
            log_error(logger, "Error: Dirección física %d fuera de los límites", dir_actual);
            return false;
        }

        if (stick_destino->socket_datos == -1) {
            log_error(logger, "No hay conexión de datos con el stick [%u, %u)",
                      stick_destino->base, stick_destino->limite);
            return false;
        }

        uint32_t offset_interno = dir_actual - stick_destino->base;
        uint32_t espacio_disponible_en_stick = (stick_destino->limite - stick_destino->base) - offset_interno;
        uint32_t bytes_restantes = tamanio - bytes_procesados;
        uint32_t a_procesar = (bytes_restantes < espacio_disponible_en_stick) ? bytes_restantes : espacio_disponible_en_stick;

        t_paquete* paquete = crear_paquete(es_escritura ? ESCRIBIR_STICK : LEER_STICK);
        if (es_escritura) {
            adherir_buffer(paquete, sizeof(uint32_t) * 2 + a_procesar);
            buffer_agregar_uint32(paquete->buffer, offset_interno);
            buffer_agregar_uint32(paquete->buffer, a_procesar);
            agregar_a_buffer(paquete->buffer, (char*)buffer_datos + bytes_procesados, a_procesar);
        } else {
            adherir_buffer(paquete, sizeof(uint32_t) * 2);
            buffer_agregar_uint32(paquete->buffer, offset_interno);
            buffer_agregar_uint32(paquete->buffer, a_procesar);
        }

        pthread_mutex_lock(&stick_destino->mutex_datos);
        enviar_paquete(paquete, stick_destino->socket_datos);
        t_paquete* resp = recibir_paquete(stick_destino->socket_datos);
        pthread_mutex_unlock(&stick_destino->mutex_datos);

        if (resp == NULL) {
            disparar_bsod(logger);
            return false;
        }

        if (!es_escritura && resp->opcode == LECTURA_STICK_OK) {
            leer_de_buffer(resp->buffer, (char*)buffer_datos + bytes_procesados, a_procesar);
        }
        eliminar_paquete(resp);
        bytes_procesados += a_procesar;
    }
    return true;
}