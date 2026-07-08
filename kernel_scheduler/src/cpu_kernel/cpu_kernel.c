#include "cpu_kernel.h"

void enviar_dispatch_a_cpu(t_cpu* cpu, t_proceso* proceso) {
    //Scheduler envía a CPU el proceso que debe ejecutar.
    t_paquete* paquete = crear_paquete(DISPATCH_PROCESO);

    adherir_buffer(paquete, 
                   sizeof(uint32_t)   // PID
                 + sizeof(uint32_t));  // PC 

    buffer_agregar_uint32(paquete->buffer, proceso->pcb.pid);
    buffer_agregar_uint32(paquete->buffer, proceso->pcb.pc);

    enviar_paquete(paquete, cpu->fd_dispatch);
}

void enviar_interrupcion_fin_quantum(t_cpu* cpu, uint32_t pid, uint32_t quantum_id) {
    //cuando termina el quantum, Scheduler le avisa a CPU por interrupt

    pthread_mutex_lock(&cpu->mutex);

    bool debe_interrumpir =
        cpu->proceso_actual != NULL &&
        cpu->proceso_actual->pcb.pid == pid &&
        cpu->quantum_id_actual == quantum_id;

    int fd_interrupt = cpu->fd_interrupt;

    pthread_mutex_unlock(&cpu->mutex);

    if (!debe_interrumpir || fd_interrupt == -1) {
        return;
    }

    t_paquete* paquete = crear_paquete(INTERRUPCION_FIN_QUANTUM);
    adherir_buffer(paquete, 0); 
    enviar_paquete(paquete, fd_interrupt);
}

void enviar_interrupcion_por_prioridad(t_cpu* cpu) { 
    pthread_mutex_lock(&cpu->mutex);
    bool cpu_ocupada = cpu->proceso_actual != NULL;
    int fd_interrupt = cpu->fd_interrupt;
    pthread_mutex_unlock(&cpu->mutex);

    if (!cpu_ocupada || fd_interrupt == -1) {
        return;
    }

    t_paquete* paquete = crear_paquete(INTERRUPCION_PRIORIDAD);
    adherir_buffer(paquete, 0);
    enviar_paquete(paquete, fd_interrupt);
}

void enviar_interrupcion_compactacion(t_cpu* cpu)
{
    pthread_mutex_lock(&cpu->mutex);
    bool cpu_ocupada = cpu->proceso_actual != NULL;
    int fd_interrupt = cpu->fd_interrupt;
    pthread_mutex_unlock(&cpu->mutex);

    if (!cpu_ocupada || fd_interrupt == -1) {
        return;
    }

    t_paquete* paquete = crear_paquete(INICIAR_COMPACTACION);
    adherir_buffer(paquete, 0);
    enviar_paquete(paquete, fd_interrupt);
}