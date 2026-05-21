#include "io_kernel.h"
 
<<<<<<< HEAD
void bloquear_proceso_por_io(t_proceso* proceso)
{
    cambiar_estado(proceso, BLOCK);
    monitor_list_add(monitor_bloq, proceso);
}


void enviar_o_encolar_io(t_io* io, t_proceso* proceso) {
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
            char* contenido = pedir_lectura_memory(proceso->pcb.pid, proceso->direccion_logica_io,proceso->tamanio_io);
            if (contenido == NULL) {
                contenido = strdup(""); //provisorio, devuelve memory ahora contenido?
            }
            enviar_stdout_a_io(io, proceso->pcb.pid, contenido); 
            free(contenido);

        }
    }
    queue_push(io->cola_bloqueados, proceso);
    pthread_mutex_unlock(&io->mutex);

    log_info(loggerScheduler, "## (%d) encolado esperando IO %s", proceso->pcb.pid, io->tipo);
    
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

void enviar_stdout_a_io(t_io* io, uint32_t pid, char* contenido){
    uint32_t longitud = strlen(contenido) + 1;
    t_paquete* paquete = crear_paquete(IO_STDOUT);

    adherir_buffer(paquete,
                   sizeof(uint32_t)   // PID
                 + sizeof(uint32_t)   // longitud string
                 + longitud);         // contenido

    buffer_agregar_uint32(paquete->buffer, pid);
    buffer_agregar_string(paquete->buffer,
                          longitud,
                          contenido);

    enviar_paquete(paquete, io->fd);
}



void finalizar_io(t_io* io, t_paquete* paquete){
    
    pthread_mutex_lock(&io->mutex);
    t_proceso* proceso = io->proceso_actual;
    pthread_mutex_unlock(&io->mutex);


    if (strcmp(io->tipo, "STDIN") == 0) {
        uint32_t tamanio_datos = buffer_leer_uint32(paquete->buffer);
        char* datos = buffer_leer_string(paquete->buffer, tamanio_datos);
        pedir_escritura_memory(proceso->pcb.pid, proceso->direccion_logica_io, proceso->tamanio_io, datos);
        free(datos);
    }

    pthread_mutex_lock(&monitor_bloq->mutex);
    list_remove_element(monitor_bloq->list, proceso);
    pthread_mutex_unlock(&monitor_bloq->mutex);

    mover_a_ready(proceso);

    log_info(loggerScheduler, "## (%d) finalizó IO y pasa a READY", proceso->pcb.pid);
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
=======
void enviar_sleep_a_io(t_io* io, uint32_t pid, uint32_t tiempo_ms) {
    t_paquete* paquete = crear_paquete(SLEEP_IO);
>>>>>>> origin/KernelScheduler-MutexyBlock

    adherir_buffer(paquete,
                   sizeof(uint32_t)   // PID
                 + sizeof(uint32_t)); // tiempo

    buffer_agregar_uint32(paquete->buffer, pid);
    buffer_agregar_uint32(paquete->buffer, tiempo_ms);

    enviar_paquete(paquete, io->fd);
}
