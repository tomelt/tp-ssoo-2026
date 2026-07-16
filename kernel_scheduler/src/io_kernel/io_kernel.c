#include "io_kernel.h"
 
void bloquear_proceso_por_io(t_proceso* proceso)
{
    cambiar_estado(proceso, BLOCK);
    proceso->bloqueo_id_actual++; 
    monitor_list_add(monitor_bloq, proceso);
    iniciar_timer_suspension(proceso);
}


void enviar_o_encolar_io(t_io* io, t_proceso* proceso) {

    if (io == NULL) {
        log_error(
            loggerScheduler,
            "Se intentó enviar PID %d a una IO NULL",
            proceso != NULL ? proceso->pcb.pid : -1
        );
        return;
    }

    if (proceso == NULL) {
        log_error(loggerScheduler, "Se intentó enviar un proceso NULL a IO %s", io->tipo);
        return;
    }

    pthread_mutex_lock(&io->mutex);

    if (io->proceso_actual == NULL) {
        io->proceso_actual = proceso;
        pthread_mutex_unlock(&io->mutex);

        if (strcmp(io->tipo, "SLEEP") == 0) {
            enviar_sleep_a_io(io, proceso->pcb.pid, proceso->tiempo_sleep_io);
        }
        else if (strcmp(io->tipo, "STDIN") == 0) {
            enviar_stdin_a_io(io, proceso->pcb.pid, proceso->tamanio_io);
        }
        else if (strcmp(io->tipo, "STDOUT") == 0) {
            char* contenido = pedir_lectura_memory(
                proceso->pcb.pid,
                proceso->direccion_logica_io,
                proceso->tamanio_io
            );

            if (contenido == NULL) {
                log_error(loggerScheduler, "No se pudo leer memoria para STDOUT del PID %d", proceso->pcb.pid);

                if (proceso->pcb.estado == BLOCK) {
                    pthread_mutex_lock(&monitor_bloq->mutex);
                    list_remove_element(monitor_bloq->list, proceso);
                    pthread_mutex_unlock(&monitor_bloq->mutex);
                }
                else if (proceso->pcb.estado == SUSP_BLOCK) {
                    pthread_mutex_lock(&monitor_susp_block->mutex);
                    list_remove_element(monitor_susp_block->list, proceso);
                    pthread_mutex_unlock(&monitor_susp_block->mutex);
                }

                mover_a_exit_con_motivo(proceso, "ERROR_LECTURA_MEMORIA_STDOUT");

                pthread_mutex_lock(&io->mutex);

                io->proceso_actual = NULL;

                if (!queue_is_empty(io->cola_bloqueados)) {
                    t_proceso* siguiente = queue_pop(io->cola_bloqueados);
                    pthread_mutex_unlock(&io->mutex);

                    enviar_o_encolar_io(io, siguiente);
                    return;
                }

                pthread_mutex_unlock(&io->mutex);
                return;
            }

            enviar_stdout_a_io(io, proceso->pcb.pid, contenido, proceso->tamanio_io);
            free(contenido);
        }

        log_info(loggerScheduler, "(%d) enviado a IO %s", proceso->pcb.pid, io->tipo);
        return;
    }

    queue_push(io->cola_bloqueados, proceso);
    pthread_mutex_unlock(&io->mutex);
    log_info(loggerScheduler, "(%d) encolado esperando IO %s", proceso->pcb.pid, io->tipo);
}


void enviar_sleep_a_io(t_io* io, uint32_t pid, uint32_t tiempo_ms){
    t_paquete* paquete = crear_paquete(IO_SLEEP);

    adherir_buffer(paquete,
                   sizeof(uint32_t)   // PID
                 + sizeof(uint32_t)); // tiempo

    buffer_agregar_uint32(paquete->buffer, pid);
    buffer_agregar_uint32(paquete->buffer, tiempo_ms);

    enviar_paquete(paquete, io->fd);
}

void enviar_stdin_a_io(t_io* io, uint32_t pid, uint32_t tamanio){
    t_paquete* paquete = crear_paquete(IO_STDIN);

    adherir_buffer(paquete,
                   sizeof(uint32_t)   // PID
                 + sizeof(uint32_t)); // tamaño a leer

    buffer_agregar_uint32(paquete->buffer, pid);
    buffer_agregar_uint32(paquete->buffer, tamanio);

    enviar_paquete(paquete, io->fd);
}

void enviar_stdout_a_io(t_io* io, uint32_t pid, char* contenido, uint32_t tamanio)
{
    t_paquete* paquete = crear_paquete(IO_STDOUT);

    adherir_buffer(paquete,
                   sizeof(uint32_t)   // PID
                 + sizeof(uint32_t)   // tamanio
                 + tamanio);          // bytes

    buffer_agregar_uint32(paquete->buffer, pid);
    buffer_agregar_uint32(paquete->buffer, tamanio);
    agregar_a_buffer(paquete->buffer, contenido, tamanio);

    enviar_paquete(paquete, io->fd);
}



void finalizar_io(t_io* io, t_paquete* paquete)
{
    pthread_mutex_lock(&io->mutex);
    t_proceso* proceso = io->proceso_actual;
    pthread_mutex_unlock(&io->mutex);

    if (proceso == NULL) {
        log_error(loggerScheduler, "Finalizó IO pero no hay proceso actual");
        return;
    }

    if (proceso->pcb.estado == EXIT) {
        log_warning(loggerScheduler, "Finalizó IO del PID %d pero el proceso ya estaba en EXIT", proceso->pcb.pid);

        pthread_mutex_lock(&io->mutex);

        io->proceso_actual = NULL;

        if (!queue_is_empty(io->cola_bloqueados)) {
            t_proceso* siguiente = queue_pop(io->cola_bloqueados);
            pthread_mutex_unlock(&io->mutex);

            enviar_o_encolar_io(io, siguiente);
            return;
        }

        pthread_mutex_unlock(&io->mutex);
        return;
    }

    if (strcmp(io->tipo, "STDIN") == 0) {
        uint32_t tamanio_datos = buffer_leer_uint32(paquete->buffer);

        char* datos = malloc(tamanio_datos);
        leer_de_buffer(paquete->buffer, datos, tamanio_datos);

        bool ok = pedir_escritura_memory(
            proceso->pcb.pid,
            proceso->direccion_logica_io,
            proceso->tamanio_io,
            datos
        );

        free(datos);

        if (!ok) {
            log_error(loggerScheduler, "No se pudo escribir en memoria para STDIN del PID %d", proceso->pcb.pid);

            if (proceso->pcb.estado == BLOCK) {
                pthread_mutex_lock(&monitor_bloq->mutex);
                list_remove_element(monitor_bloq->list, proceso);
                pthread_mutex_unlock(&monitor_bloq->mutex);
            }
            else if (proceso->pcb.estado == SUSP_BLOCK) {
                pthread_mutex_lock(&monitor_susp_block->mutex);
                list_remove_element(monitor_susp_block->list, proceso);
                pthread_mutex_unlock(&monitor_susp_block->mutex);
            }

            mover_a_exit_con_motivo(proceso, "ERROR_ESCRITURA_MEMORIA_STDIN");

            pthread_mutex_lock(&io->mutex);

            io->proceso_actual = NULL;

            if (!queue_is_empty(io->cola_bloqueados)) {
                t_proceso* siguiente = queue_pop(io->cola_bloqueados);
                pthread_mutex_unlock(&io->mutex);

                enviar_o_encolar_io(io, siguiente);
                return;
            }

            pthread_mutex_unlock(&io->mutex);
            return;
        }
    }
    pthread_mutex_lock(&mutex_salida_de_block);

    if (proceso->pcb.estado == BLOCK) {
        pthread_mutex_lock(&monitor_bloq->mutex);
        list_remove_element(monitor_bloq->list, proceso);
        pthread_mutex_unlock(&monitor_bloq->mutex);

        mover_a_ready(proceso);
        log_info(loggerScheduler, "## (%d) finalizó IO y pasa a READY", proceso->pcb.pid);
    }
    else if (proceso->pcb.estado == SUSP_BLOCK) {
        pthread_mutex_lock(&monitor_susp_block->mutex);
        list_remove_element(monitor_susp_block->list, proceso);
        pthread_mutex_unlock(&monitor_susp_block->mutex);

        cambiar_estado(proceso, SUSP_READY);
        agregar_a_susp_ready_ordenado(proceso);

        log_info(loggerScheduler, "## (%d) finalizó IO y pasa a SUSP. READY", proceso->pcb.pid);
        intentar_desuspender_procesos();
    }

    pthread_mutex_unlock(&mutex_salida_de_block);

    pthread_mutex_lock(&io->mutex);

    io->proceso_actual = NULL;

    if (!queue_is_empty(io->cola_bloqueados)) {
        t_proceso* siguiente = queue_pop(io->cola_bloqueados);

        pthread_mutex_unlock(&io->mutex);
        enviar_o_encolar_io(io, siguiente);
        return;
    }

    pthread_mutex_unlock(&io->mutex);
}