#include "atenderCliente.h"

void* hilo_atender_cliente(void* arg) {
    //Quiero abstraerlo pero no se si los paso por referencia puedo lograr que se guarden los valores que quiero
    argsCliente* args = (argsCliente*)arg;
    int socket = args->socketCliente;
    t_log* logger = args->logger;
    free(args);

    atenderClienteScheduler(socket, logger);

    return NULL;
}

void atenderClienteScheduler(int socket, t_log* logger){
    t_paquete* paquete = recibir_paquete(socket);
    if(paquete == NULL){
        log_warning(logger, "Cliente desconectado durante handshake");
        return;
    }

    switch (paquete->opcode)
    {
    case CPU_DISPATCH_HANDSHAKE:
        responderCpuDispatch(paquete, socket,logger);
        confirmarHandshake(socket);
        eliminar_paquete(paquete); 
        atender_cpu(socket, logger);
        break;
<<<<<<< HEAD
    case CPU_INTERRUPT_HANDSHAKE:
        responderCpuInterrupt(paquete, socket,logger);
        confirmarHandshake(socket);
        eliminar_paquete(paquete);
        break;
=======

>>>>>>> origin/KernelScheduler-MutexyBlock
    case IO_HANDSHAKE:
        responderIo(paquete,socket, logger);
        confirmarHandshake(socket);
        eliminar_paquete(paquete);
        atender_io(socket, logger);


        break;
    
    case SLEEP_OP:
    {
        uint32_t tiempo_ms = buffer_leer_uint32(paquete->buffer);

        pthread_mutex_lock(&cpu->mutex);
        t_proceso* proceso = cpu->proceso_actual;
        cpu->proceso_actual = NULL;
        pthread_mutex_unlock(&cpu->mutex);

        log_info(logger, "## (%d) - Solicitó syscall: SLEEP",
                proceso->pcb.pid);

        // 1. Buscar IO de tipo SLEEP disponible
        t_io* io = buscar_io_por_tipo("SLEEP");
        if (io == NULL) {
            log_error(logger, "No hay IO de tipo SLEEP conectada");
            
            mover_a_exit(proceso);
            sem_post(&sem_cpu_disponible);
            break;
        }

        // 2. Pasar proceso a BLOCK
        cambiar_estado(proceso, BLOCK);
        monitor_list_add(monitor_bloq, proceso);

        // 3. Registrar en la IO quién está esperando
        pthread_mutex_lock(&io->mutex);
        io->proceso_actual = proceso;
        io->ocupada = true;
        pthread_mutex_unlock(&io->mutex);

        // 4. Mandar el pedido a la IO
        enviar_sleep_a_io(io, proceso->pcb.pid, tiempo_ms);

        // 5. CPU queda libre
        sem_post(&sem_cpu_disponible);
        break;
    }

    case MUTEX_CREATE_OP:
    {
        uint32_t tam = buffer_leer_uint32(paquete->buffer);
        char* nombre = buffer_leer_string(paquete->buffer, tam);

        log_info(logger, "## (%d) - Solicitó syscall: MUTEX_CREATE",
                cpu->proceso_actual->pcb.pid);

        mutex_create(nombre);
        free(nombre);
        break;
    }

    case MUTEX_LOCK_OP:
    {
        uint32_t tam = buffer_leer_uint32(paquete->buffer);
        char* nombre = buffer_leer_string(paquete->buffer, tam);

        log_info(logger, "## (%d) - Solicitó syscall: MUTEX_LOCK",
                cpu->proceso_actual->pcb.pid);

        mutex_lock(nombre, cpu);
        free(nombre);
        break;
    }

    case MUTEX_UNLOCK_OP:
    {
        uint32_t tam = buffer_leer_uint32(paquete->buffer);
        char* nombre = buffer_leer_string(paquete->buffer, tam);

        log_info(logger, "## (%d) - Solicitó syscall: MUTEX_UNLOCK",
                cpu->proceso_actual->pcb.pid);

        mutex_unlock(nombre, cpu);
        free(nombre);
        break;
    }
    
    default:
        log_warning(logger, "Opcode desconocido: %d", paquete->opcode);
        eliminar_paquete(paquete);

        break;
    }
}


void responderCpuDispatch(t_paquete* paquete,int socket, t_log* logger)
{
    uint32_t idCpu = buffer_leer_uint32(paquete->buffer);
    log_info(logger,"## CPU %u Dispatch conectada",idCpu);
    registrar_cpu_dispatch(idCpu, socket);
}

void responderCpuInterrupt(t_paquete* paquete,int socket, t_log* logger)
{
    uint32_t idCpu = buffer_leer_uint32(paquete->buffer);
    log_info(logger, "## CPU %u Interrupt conectada",idCpu);
    registrar_cpu_interrupt(idCpu, socket);
}

void responderIo(t_paquete* paquete,int socket, t_log* logger){
    uint32_t tamanio = buffer_leer_uint32(paquete->buffer);
    char* nombre = buffer_leer_string(paquete->buffer, tamanio);
    log_info(logger, "## IO %s Conectada", nombre);
    registrar_io(nombre, socket);
    free(nombre);
}


void atender_cpu(int socket, t_log* logger)
{
    while (1) {
        t_paquete* paquete = recibir_paquete(socket);

        if (paquete == NULL) {
            log_info(logger, "CPU desconectada");
            close(socket);
            return;
        }

        paquete_cpu(paquete, socket, logger);

        eliminar_paquete(paquete);
    }
}







void atender_io(int socket, t_log* logger)
{
    while (1) {
        t_paquete* paquete = recibir_paquete(socket);

        if (paquete == NULL) {
            log_warning(logger, "IO desconectada");
            close(socket);
            return;
        }

        paquete_io(paquete, socket, logger);

        eliminar_paquete(paquete);
    }
}





void paquete_cpu(t_paquete* paquete, int socket, t_log* logger)
{
    t_cpu* cpu = buscar_cpu_por_socket_dispatch(socket);

    if (cpu == NULL) {
        log_warning(logger, "CPU no encontrada para socket %d ", socket);
        return;
    }
    switch (paquete->opcode){
    case CPU_FIN_QUANTUM:
    {
        uint32_t pid = buffer_leer_uint32(paquete->buffer);
        uint32_t pc = buffer_leer_uint32(paquete->buffer);

        pthread_mutex_lock(&cpu->mutex);
        if (cpu->proceso_actual != NULL && cpu->proceso_actual->pcb.pid == pid) {
            cpu->proceso_actual->pcb.pc = pc; // guarda pc actualizado
        }
        pthread_mutex_unlock(&cpu->mutex);

        desalojar_por_fin_de_quantum(cpu);
        break;
    }
    case IO_SLEEP:
    {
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
        if (io_sleep == NULL) {
            log_error(logger, "No hay IO de tipo SLEEP conectada");
            break;
        }
        enviar_o_encolar_io(io_sleep, proceso);
        break;
    }
    
    case IO_STDIN:
    {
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

    break;
    }
    case IO_STDOUT:
    {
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

    case FIN_PROCESO:
    {
        pthread_mutex_lock(&cpu->mutex);
        t_proceso* proceso = cpu->proceso_actual;
        cpu->proceso_actual = NULL; 
        pthread_mutex_unlock(&cpu->mutex);

        if (proceso != NULL) {
            mover_a_exit(proceso);
        }

        sem_post(&sem_cpu_disponible);
        break;
    }

    case SLEEP_OP:
    {
        uint32_t tiempo_ms = buffer_leer_uint32(paquete->buffer);

        pthread_mutex_lock(&cpu->mutex);
        t_proceso* proceso = cpu->proceso_actual;
        cpu->proceso_actual = NULL;
        pthread_mutex_unlock(&cpu->mutex);

        log_info(logger, "## (%d) - Solicitó syscall: SLEEP",
                proceso->pcb.pid);

        proceso->tiempo_sleep = tiempo_ms;

        // Pasar a BLOCK y liberar CPU, siempre
        cambiar_estado(proceso, BLOCK);
        monitor_list_add(monitor_bloq, proceso);
        sem_post(&sem_cpu_disponible);

        if (io_sleep == NULL) {
            log_error(logger, "No hay IO de tipo SLEEP conectada");
            break;
        }
        enviar_o_encolar_io(io_sleep, proceso);
        break;
    }

    default:
        log_warning(logger, "Opcode inválido para CPU : %d", paquete->opcode);
        break;
    }
}



void paquete_io(t_paquete* paquete, int socket, t_log* logger){
    t_io* io = buscar_io_por_socket(socket);

    switch (paquete->opcode)
    {
    
    case IO_FIN:
<<<<<<< HEAD
        finalizar_io(io, paquete);
        log_info(logger, "IO finalizó operación");
=======
    {
        // Encontrar la IO por socket
        t_io* io = buscar_io_por_socket(socket);
        if (io == NULL) {
            log_error(logger, "IO_FIN: no se encontró la IO");
            break;
        }

        // Recuperar proceso que estaba ejecutando
        pthread_mutex_lock(&io->mutex);
        t_proceso* proceso = io->proceso_actual;
        io->proceso_actual = NULL;
        pthread_mutex_unlock(&io->mutex);

        if (proceso == NULL) {
            log_error(logger, "IO_FIN: no había proceso esperando");
            break;
        }

        //Mover a READY
        log_info(logger, "## (%d) finalizó IO y pasa a READY",
                proceso->pcb.pid);
        monitor_list_remove_element(monitor_bloq, proceso);
        mover_a_ready(proceso);

        //Ver si hay alguien esperando en la cola
        pthread_mutex_lock(&io->mutex);
        t_proceso* siguiente = queue_pop(io->cola_bloqueados);

        if (siguiente != NULL) {
            io->proceso_actual = siguiente;
            io->ocupada        = true;
            pthread_mutex_unlock(&io->mutex);

            enviar_sleep_a_io(io, siguiente->pcb.pid, siguiente->tiempo_sleep);
        } else {
            io->ocupada = false;
            pthread_mutex_unlock(&io->mutex);
        }
>>>>>>> origin/KernelScheduler-MutexyBlock
        break;
    }

    default:
        log_warning(logger, "Opcode inválido para IO: %d", paquete->opcode);
        break;
        
}