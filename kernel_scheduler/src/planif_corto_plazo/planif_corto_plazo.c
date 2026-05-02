#include "planif_corto_plazo.h"

t_algoritmo_planif algoritmo_actual;
uint32_t quantum_ms;

void iniciar_planif_corto_plazo(){
    pthread_create(&hilo_corto_plazo, NULL, hilo_fn_corto_plazo,NULL);
    pthread_detach(hilo_corto_plazo);
}

void* hilo_fn_corto_plazo(void* arg){

    while (1)
    {
        sem_wait(&sem_hay_en_ready);
        sem_wait(&sem_cpu_disponible);

        t_cpu* cpu = obtener_cpu_libre();
        if(cpu == NULL){
            sem_post(&sem_cpu_disponible);
            sem_post(&sem_hay_en_ready);
            continue;
        }

        t_proceso* proceso = sacar_de_ready();
        if(proceso == NULL){
            sem_post(&sem_cpu_disponible);
            continue;
        }

        mover_a_exec(proceso, cpu);

        //...
    }
    return NULL;
    
}

void mover_a_exec(t_proceso* proceso, t_cpu* cpu){

    cambiar_estado(proceso, EXEC);
    // envio a la cpu el pid (?) 

    pthread_mutex_lock(&cpu->mutex);
    cpu->proceso_actual = proceso;
    pthread_mutex_unlock(&cpu->mutex);

    // FALTA SERIALIZACION Y ENVIAR  PID Y PC a la CPU por fd_dispatch

    log_info(loggerScheduler,
        "Proceso %d enviado a CPU %d",
        proceso->pcb.pid, cpu->id);

}

void desalojar_por_fin_de_quantum(t_proceso* proceso){

    log_info(loggerScheduler, 
            "## (%d) - Desalojado por fin de quantum", 
            proceso->pcb.pid);

    mover_a_ready(proceso); 

}

t_proceso* sacar_de_ready(){

    return monitor_list_remove(monitor_ready, 0);
    /*
    pthread_mutex_lock(&mutex_lista_ready);
    t_proceso* proceso = list_remove(lista_ready,0);
    pthread_mutex_unlock(&mutex_lista_ready);

    return proceso; 
    */
}

t_cpu* obtener_cpu_libre() {
    t_cpu* libre = NULL;
    
    pthread_mutex_lock(&monitor_cpus->mutex);
        for (int i = 0; i < list_size(monitor_cpus->list); i++) {
            t_cpu* cpu = list_get(monitor_cpus->list, i);
            pthread_mutex_lock(&cpu->mutex);
                if (cpu->proceso_actual == NULL) {
                    libre = cpu;
                    pthread_mutex_unlock(&cpu->mutex);
                    break;
                }
            pthread_mutex_unlock(&cpu->mutex);
        }
    pthread_mutex_unlock(&monitor_cpus->mutex);
    
    return libre;
}
/*
t_cpu* obtener_cpu_libre() {
    t_cpu* libre = NULL;
    pthread_mutex_lock(&mutex_lista_cpus);
        for (int i = 0; i < list_size(lista_cpus); i++) {
            t_cpu* cpu = list_get(lista_cpus, i);
            pthread_mutex_lock(&cpu->mutex);
                if (cpu->proceso_actual == NULL) {
                    libre = cpu;
                    pthread_mutex_unlock(&cpu->mutex);
                    break;
                }
            pthread_mutex_unlock(&cpu->mutex);
        }
    pthread_mutex_unlock(&mutex_lista_cpus);
    return libre;
}
*/