#include "planif_corto_plazo.h"
#include "../planif_largo_plazo/planif_largo_plazo.h"
t_algoritmo_planif algoritmo_actual;
uint32_t quantum_ms;

void iniciar_planif_corto_plazo(){
    pthread_create(&hilo_planif_corto_plazo, NULL, hilo_fn_corto_plazo,NULL);
    pthread_detach(hilo_planif_corto_plazo);
}

void* hilo_fn_corto_plazo(void* arg){

    while (1)
    {
        sem_wait(&sem_procesos_en_ready);
        sem_wait(&sem_cpu_disponible);

        t_cpu* cpu = obtener_cpu_libre();

        if(cpu == NULL){
            sem_post(&sem_cpu_disponible);
            sem_post(&sem_procesos_en_ready);
            continue;
        }


        t_proceso* proceso = sacar_de_ready();
        if(proceso == NULL){
            sem_post(&sem_cpu_disponible);
            continue;
        }

        mover_a_exec(proceso, cpu);

    }
    return NULL;
    
}

void mover_a_exec(t_proceso* proceso, t_cpu* cpu){

    cambiar_estado(proceso, EXEC);

    pthread_mutex_lock(&cpu->mutex);
    cpu->proceso_actual = proceso;
    pthread_mutex_unlock(&cpu->mutex);


    enviar_dispatch_a_cpu(cpu, proceso);

    log_info(loggerScheduler,
        "Proceso %d enviado a CPU %d",
        proceso->pcb.pid, cpu->id);

    switch (algoritmo_actual)
    {
    case FIFO:
        //no hace nada
        break;

    case RR:
        iniciar_timer_quantum(cpu); 
        break;
    
    default:
        break;
    }

}

void iniciar_timer_quantum(t_cpu* cpu) { 
    //un hilo timer para no bloquear el planificador corto.
    pthread_t timer;
    pthread_create(&timer, NULL, hilo_timer_quantum, cpu);
    pthread_detach(timer);
}

void* hilo_timer_quantum(void* arg) { 

    t_cpu* cpu = (t_cpu*) arg;

    pthread_mutex_lock(&cpu->mutex);
    t_proceso* proceso_del_quantum = cpu->proceso_actual;
    //bool sigue_ocupada = cpu->proceso_actual != NULL;
    pthread_mutex_unlock(&cpu->mutex);
    usleep(quantum_ms * 1000); 
    pthread_mutex_lock(&cpu->mutex);
    if (cpu->proceso_actual != NULL && cpu->proceso_actual == proceso_del_quantum) {
        enviar_interrupcion_fin_quantum(cpu);
    }
    pthread_mutex_unlock(&cpu->mutex);

    return NULL;
}

void desalojar_por_fin_de_quantum(t_cpu* cpu){  //cuando cpu confirma FIN DE QUANTUM

    pthread_mutex_lock(&cpu->mutex);
    t_proceso* proceso = cpu->proceso_actual;
    cpu->proceso_actual = NULL; // la cpu deja de ejecutar ese proceso
    pthread_mutex_unlock(&cpu->mutex);

    if (proceso == NULL) {
        sem_post(&sem_cpu_disponible);
        return;
    }


    log_info(loggerScheduler, 
            "## (%d) - Desalojado por fin de quantum", 
            proceso->pcb.pid);


    mover_a_ready(proceso);
    sem_post(&sem_cpu_disponible);
    

}

t_proceso* sacar_de_ready(){
    if (monitor_list_is_empty(monitor_ready)) {
        return NULL;
    }
    return monitor_list_remove(monitor_ready, 0);
    
}

t_cpu* obtener_cpu_libre() {
    t_cpu* libre = NULL;
    
    pthread_mutex_lock(&monitor_cpus->mutex);
        for (int i = 0; i < list_size(monitor_cpus->list); i++) {
            t_cpu* cpu = list_get(monitor_cpus->list, i);

            pthread_mutex_lock(&cpu->mutex);

                if (cpu->proceso_actual == NULL && cpu->fd_dispatch != -1 && cpu->fd_interrupt != -1) { 
                    libre = cpu;
                    pthread_mutex_unlock(&cpu->mutex);
                    break;
                }
            pthread_mutex_unlock(&cpu->mutex);
        }
    pthread_mutex_unlock(&monitor_cpus->mutex);
    
    return libre;
}



void liberar_cpu(t_cpu* cpu){
    pthread_mutex_lock(&cpu->mutex);

    cpu->proceso_actual = NULL; // Libero cpu

    pthread_mutex_unlock(&cpu->mutex);
    sem_post(&sem_cpu_disponible);
}



