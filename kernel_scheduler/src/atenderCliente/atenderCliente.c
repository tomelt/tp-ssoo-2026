#include "atenderCliente.h"
#include "../planif_largo_plazo/planif_largo_plazo.h" 
#include <unistd.h>

void* hilo_atender_cliente(void* arg) {
    argsCliente* args = (argsCliente*)arg;
    int socket = args->socketCliente;
    t_log* logger = args->logger;
    free(args);

    atenderClienteScheduler(socket, logger);

    return NULL;
}

void atenderClienteScheduler(int socket, t_log* logger) {
    while (1) {
        t_paquete* paquete = recibir_paquete(socket);

        if (paquete == NULL) {
            log_warning(logger, "Cliente desconectado en socket %d", socket);

            manejar_desconexion_cpu_por_socket(socket);
            manejar_desconexion_io_por_socket(socket);

            close(socket);
            return;
        }

        switch (paquete->opcode) {

            case CPU_DISPATCH_HANDSHAKE:
                responderCpuDispatch(paquete, socket, logger);
                confirmarHandshake(socket);
                break;

            case CPU_INTERRUPT_HANDSHAKE:
                responderCpuInterrupt(paquete, socket, logger);
                confirmarHandshake(socket);
                break;

            case IO_HANDSHAKE:
                responderIo(paquete, socket, logger);
                confirmarHandshake(socket);
                break;

            case CPU_DESALOJO_PRIORIDAD:
            case CPU_FIN_QUANTUM:
            case SLEEP_OP:
            case STDIN_OP:
            case STDOUT_OP:
            case FIN_PROCESO:
            case SEG_FAULT_OP:
            case MEM_ALLOC_OP:    // NUEVO
            case MEM_FREE_OP:     // NUEVO
            case INIT_PROC_OP:
            case MUTEX_CREATE_OP:
            case MUTEX_LOCK_OP:
            case MUTEX_UNLOCK_OP:
                paquete_cpu(paquete, socket, logger);
                break;

            case IO_FIN:
                paquete_io(paquete, socket, logger);
                break;

                
            // BSOD
            case MEMORIA_CORRUPTA: 
                finalizar_todos_los_procesos_por_bsod(); 
                break; 

            default:
                log_warning(logger, "Opcode desconocido: %d", paquete->opcode);
                break;
        }
        eliminar_paquete(paquete);
    }

}


void responderCpuDispatch(t_paquete* paquete, int socket, t_log* logger)
{
    uint32_t idCpu = buffer_leer_uint32(paquete->buffer);
    log_info(logger, "CPU %u Dispatch conectada", idCpu);
    registrar_cpu_dispatch(idCpu, socket);
}

void responderCpuInterrupt(t_paquete* paquete, int socket, t_log* logger)
{
    uint32_t idCpu = buffer_leer_uint32(paquete->buffer);
    log_info(logger, "CPU %u Interrupt conectada", idCpu);
    registrar_cpu_interrupt(idCpu, socket);
}

void responderIo(t_paquete* paquete, int socket, t_log* logger)
{
    uint32_t tamanio = buffer_leer_uint32(paquete->buffer);
    char* nombre = buffer_leer_string(paquete->buffer, tamanio);
    log_info(logger, "IO %s Conectada", nombre);
    registrar_io(nombre, socket);
    free(nombre);
}

static void finalizar_por_io_inexistente(t_cpu* cpu, t_proceso* proceso, char* tipo_io, t_log* logger)
{
    if (proceso == NULL) {
        log_error(logger, "CPU %d solicitó IO %s pero no tenía proceso en EXEC", cpu->id, tipo_io);
        sem_post(&sem_cpu_disponible);
        return;
    }

    log_error(
        logger,
        "(%d) solicitó IO %s pero no hay instancia conectada",
        proceso->pcb.pid,
        tipo_io
    );

    mover_a_exit_con_motivo(proceso, "IO_INEXISTENTE");

    sem_post(&sem_cpu_disponible);
}

void paquete_cpu(t_paquete* paquete, int socket, t_log* logger)
{
    t_cpu* cpu = buscar_cpu_por_socket_dispatch(socket);

    if (cpu == NULL) {
        log_warning(logger, "CPU no encontrada para socket %d", socket);
        return;
    }

    pthread_mutex_lock(&cpu->mutex);
    bool cpu_conectada = cpu->conectada && cpu->fd_dispatch == socket;
    pthread_mutex_unlock(&cpu->mutex);

    if (!cpu_conectada) {
        log_warning(logger, "Se recibió paquete de una CPU desconectada en socket %d", socket);
        return;
    }

    switch (paquete->opcode) {

        case CPU_FIN_QUANTUM: {
            uint32_t pid = buffer_leer_uint32(paquete->buffer);
            uint32_t pc = buffer_leer_uint32(paquete->buffer);

            pthread_mutex_lock(&cpu->mutex);
            if (cpu->proceso_actual != NULL && cpu->proceso_actual->pcb.pid == pid) {
                cpu->proceso_actual->pcb.pc = pc;
            }
            pthread_mutex_unlock(&cpu->mutex);

            desalojar_proceso_cpu(cpu);
            break;
        }

        case CPU_DESALOJO_PRIORIDAD: { 
            uint32_t pid = buffer_leer_uint32(paquete->buffer);
            uint32_t pc = buffer_leer_uint32(paquete->buffer);

            pthread_mutex_lock(&cpu->mutex);
            if (cpu->proceso_actual != NULL && cpu->proceso_actual->pcb.pid == pid) {
                cpu->proceso_actual->pcb.pc = pc;
            }
            pthread_mutex_unlock(&cpu->mutex);

            desalojar_proceso_cpu(cpu); 
            break;
        }

        case SLEEP_OP: {
            uint32_t tiempo_ms = buffer_leer_uint32(paquete->buffer);

            pthread_mutex_lock(&cpu->mutex);
            t_proceso* proceso = cpu->proceso_actual;
            cpu->proceso_actual = NULL;
            confirmar_cpu_liberada_por_compactacion();
            pthread_mutex_unlock(&cpu->mutex);

            if (proceso == NULL) {
                log_error(loggerScheduler, "CPU %d solicitó SLEEP pero no tenía proceso actual", cpu->id);
                sem_post(&sem_cpu_disponible);
                break;
            }

            log_info(loggerScheduler, "## (%d) - Solicitó syscall: SLEEP", proceso->pcb.pid);

            proceso->tiempo_sleep_io = tiempo_ms;

            t_io* io = buscar_io_por_tipo("SLEEP");

            if (io == NULL) {
                finalizar_por_io_inexistente(cpu, proceso, "SLEEP", logger);
                break;
            }

            bloquear_proceso_por_io(proceso);
            sem_post(&sem_cpu_disponible);

            enviar_o_encolar_io(io, proceso);
            break;
        }

        case STDIN_OP: {
            uint32_t direccion_logica = buffer_leer_uint32(paquete->buffer);
            uint32_t tamanio = buffer_leer_uint32(paquete->buffer);

            pthread_mutex_lock(&cpu->mutex);
            t_proceso* proceso = cpu->proceso_actual;
            cpu->proceso_actual = NULL;
            confirmar_cpu_liberada_por_compactacion();
            pthread_mutex_unlock(&cpu->mutex);

            if (proceso == NULL) {
                log_error(loggerScheduler, "CPU %d solicitó STDIN pero no tenía proceso actual", cpu->id);
                sem_post(&sem_cpu_disponible);
                break;
            }

            log_info(loggerScheduler, "## (%d) - Solicitó syscall: STDIN", proceso->pcb.pid);

            proceso->direccion_logica_io = direccion_logica;
            proceso->tamanio_io = tamanio;

            t_io* io = buscar_io_por_tipo("STDIN");

             if (io == NULL) {
                finalizar_por_io_inexistente(cpu, proceso, "STDIN", logger);
                break;
            }

            bloquear_proceso_por_io(proceso);
            sem_post(&sem_cpu_disponible);

            enviar_o_encolar_io(io, proceso);
            break;
        }

        case STDOUT_OP: {
            uint32_t direccion_logica = buffer_leer_uint32(paquete->buffer);
            uint32_t tamanio = buffer_leer_uint32(paquete->buffer);

            pthread_mutex_lock(&cpu->mutex);
            t_proceso* proceso = cpu->proceso_actual;
            cpu->proceso_actual = NULL;
            confirmar_cpu_liberada_por_compactacion();
            pthread_mutex_unlock(&cpu->mutex);

             if (proceso == NULL) {
                log_error(loggerScheduler, "CPU %d solicitó STDOUT pero no tenía proceso actual", cpu->id);
                sem_post(&sem_cpu_disponible);
                break;
            }

            log_info(loggerScheduler, "## (%d) - Solicitó syscall: STDOUT", proceso->pcb.pid);

            proceso->direccion_logica_io = direccion_logica;
            proceso->tamanio_io = tamanio;

            t_io* io = buscar_io_por_tipo("STDOUT");

            if (io == NULL) {
                finalizar_por_io_inexistente(cpu, proceso, "STDOUT", logger);
                break;
            }

            bloquear_proceso_por_io(proceso);
            sem_post(&sem_cpu_disponible);

            enviar_o_encolar_io(io, proceso);
            break;
        }

        case FIN_PROCESO: {
            pthread_mutex_lock(&cpu->mutex);
            t_proceso* proceso = cpu->proceso_actual;
            cpu->proceso_actual = NULL;
            confirmar_cpu_liberada_por_compactacion();
            pthread_mutex_unlock(&cpu->mutex);

    case SLEEP_OP:
    {   
        uint32_t pid = buffer_leer_uint32(paquete->buffer);
        uint32_t tiempo_ms = buffer_leer_uint32(paquete->buffer);
        pthread_mutex_lock(&cpu->mutex);
        t_proceso* proceso = cpu->proceso_actual;
        cpu->proceso_actual = NULL;
        pthread_mutex_unlock(&cpu->mutex);
        log_info(logger, "## (%d) - Solicitó syscall: SLEEP", proceso->pcb.pid);
        
        proceso->tiempo_sleep_io = tiempo_ms;
        t_io* io = buscar_io_por_tipo("SLEEP");
        
        bloquear_proceso_por_io(proceso);
        sem_post(&sem_cpu_disponible);
        if (io == NULL) {
            log_error(logger, "No hay IO de tipo SLEEP conectada");
            break;
        }
        enviar_o_encolar_io(io , proceso);
        break;
    }
    
    case STDIN_OP:
    {
        uint32_t pid = buffer_leer_uint32(paquete->buffer);
        uint32_t direccion_logica = buffer_leer_uint32(paquete->buffer);
        uint32_t tamanio = buffer_leer_uint32(paquete->buffer);
        pthread_mutex_lock(&cpu->mutex);
        t_proceso* proceso = cpu->proceso_actual;
        cpu->proceso_actual = NULL;
        pthread_mutex_unlock(&cpu->mutex);
        
        log_info(logger, "## (%d) - Solicitó syscall: STDIN", proceso->pcb.pid); 
        // STDIN dirección lógica + tamaño.
        proceso->direccion_logica_io = direccion_logica;
        proceso->tamanio_io = tamanio;
        
        t_io* io = buscar_io_por_tipo("STDIN");
        
        bloquear_proceso_por_io(proceso);
        sem_post(&sem_cpu_disponible);
        enviar_o_encolar_io(io, proceso);

        //Nuevo
        case MEM_ALLOC_OP: {
            uint32_t id_segmento = buffer_leer_uint32(paquete->buffer);
            uint32_t tamanio = buffer_leer_uint32(paquete->buffer);

    case STDOUT_OP:
    {
        uint32_t pid = buffer_leer_uint32(paquete->buffer);
        uint32_t direccion_logica = buffer_leer_uint32(paquete->buffer);
        uint32_t tamanio = buffer_leer_uint32(paquete->buffer);
        pthread_mutex_lock(&cpu->mutex);
        t_proceso* proceso = cpu->proceso_actual;
        cpu->proceso_actual = NULL;
        pthread_mutex_unlock(&cpu->mutex);
        
        log_info(logger, "## (%d) - Solicitó syscall: STDOUT", proceso->pcb.pid);
        // STDOUT necesita dirección lógica + tamaño.
        proceso->direccion_logica_io = direccion_logica;
        proceso->tamanio_io = tamanio;
        
        t_io* io = buscar_io_por_tipo("STDOUT");
        
        bloquear_proceso_por_io(proceso);
        sem_post(&sem_cpu_disponible);
        enviar_o_encolar_io(io, proceso);
        break;
    }

            log_info(loggerScheduler, "## (%d) - Solicitó syscall: MEM_ALLOC", pid);

            bool ok = enviar_crear_segmento_a_memory(cpu, pid, id_segmento, tamanio);

            t_paquete* respuesta = crear_paquete(ok ? MEM_ALLOC_OK : MEM_ALLOC_ERROR);
            adherir_buffer(respuesta, 0);
            enviar_paquete(respuesta, cpu->fd_dispatch);
            break;
        }

        case MEM_FREE_OP: {
            uint32_t id_segmento = buffer_leer_uint32(paquete->buffer);

            uint32_t pid;
            pthread_mutex_lock(&cpu->mutex);
            pid = cpu->proceso_actual->pcb.pid;
            pthread_mutex_unlock(&cpu->mutex);

            log_info(loggerScheduler, "## (%d) - Solicitó syscall: MEM_FREE", pid);

            bool ok = enviar_eliminar_segmento_a_memory(pid, id_segmento);

            t_paquete* respuesta = crear_paquete(ok ? MEM_FREE_OK : MEM_FREE_ERROR);
            adherir_buffer(respuesta, 0);
            enviar_paquete(respuesta, cpu->fd_dispatch);
            break;
        }

        case SEG_FAULT_OP: {                              // NUEVO
            uint32_t pid = buffer_leer_uint32(paquete->buffer);

            pthread_mutex_lock(&cpu->mutex);
            t_proceso* proceso = cpu->proceso_actual;
            cpu->proceso_actual = NULL;
            confirmar_cpu_liberada_por_compactacion();
            pthread_mutex_unlock(&cpu->mutex);

            if (proceso != NULL) {
                if (proceso->pcb.pid != pid) {
                    log_warning(loggerScheduler, 
                                "Desincronización: CPU reportó SEG_FAULT del PID %d, pero tenía asignado el PID %d", 
                                pid, proceso->pcb.pid);
                }
                log_debug(loggerScheduler,
                        "(%d) CPU informó SEG_FAULT",
                        proceso->pcb.pid);

                mover_a_exit_con_motivo(proceso, "SEG_FAULT");
            }

            sem_post(&sem_cpu_disponible);
            break;
        }

        case INIT_PROC_OP: {
            uint32_t longitud = buffer_leer_uint32(paquete->buffer);
            char* path = buffer_leer_string(paquete->buffer, longitud);
            uint32_t prioridad = buffer_leer_uint32(paquete->buffer);

            pthread_mutex_lock(&cpu->mutex);
            t_proceso* proceso = cpu->proceso_actual;
            cpu->proceso_actual = NULL;
            confirmar_cpu_liberada_por_compactacion();
            pthread_mutex_unlock(&cpu->mutex);

            if (proceso != NULL) {
                log_info(loggerScheduler, "## (%d) - Solicitó syscall: INIT_PROC", proceso->pcb.pid);
            }

            t_proceso* nuevo = crear_proceso(prioridad, path);
            encolar_en_new(nuevo);
            free(path);

            if (proceso != NULL) {
                mover_a_ready(proceso);
            }

            sem_post(&sem_cpu_disponible);
            break;
        }


        case MUTEX_CREATE_OP: {
            uint32_t tam = buffer_leer_uint32(paquete->buffer);
            char* nombre = buffer_leer_string(paquete->buffer, tam);

            log_info(loggerScheduler, "## (%d) - Solicitó syscall: MUTEX_CREATE",
                     cpu->proceso_actual->pcb.pid);

            mutex_create(nombre, cpu);
            free(nombre);
            break;
        }

        case MUTEX_LOCK_OP: {
            uint32_t tam = buffer_leer_uint32(paquete->buffer);
            char* nombre = buffer_leer_string(paquete->buffer, tam);

            log_info(loggerScheduler, "## (%d) - Solicitó syscall: MUTEX_LOCK",
                     cpu->proceso_actual->pcb.pid);

            mutex_lock(nombre, cpu);
            free(nombre);
            break;
        }

        case MUTEX_UNLOCK_OP: {
            uint32_t tam = buffer_leer_uint32(paquete->buffer);
            char* nombre = buffer_leer_string(paquete->buffer, tam);

            log_info(loggerScheduler, "## (%d) - Solicitó syscall: MUTEX_UNLOCK",
                     cpu->proceso_actual->pcb.pid);

            mutex_unlock(nombre, cpu);
            free(nombre);
            break;
        }

        default:
            log_warning(logger, "Opcode inválido para CPU: %d", paquete->opcode);
            break;
    }
}


void paquete_io(t_paquete* paquete, int socket, t_log* logger)
{
    t_io* io = buscar_io_por_socket(socket);

    switch (paquete->opcode) {

        case IO_FIN:
            finalizar_io(io, paquete);
            log_info(logger, "IO finalizó operación");
            break;

        default:
            log_warning(logger, "Opcode inválido para IO: %d", paquete->opcode);
            break;
    }
}