#include "planif_largo_plazo.h"

extern t_log* loggerScheduler;


void iniciar_planif_largo_plazo(){
    pthread_create(hilo_planif_largo_plazo,NULL,planif_largo_plazo,NULL);
    pthread_detach(*hilo_planif_largo_plazo);
}

void *planif_largo_plazo(){


    t_proceso *proceso;

    while(1){

        //wait semaforo de multiprogram
        sem_wait(&llegada_proceso);

        //semaforo para el log
        pthread_mutex_lock(&mutex_log);
        log_info(loggerScheduler, "## (%d) Se crea el proceso - Estado: NEW", proceso->pcb.pid); // no se pq no conoce loggerScheduler 
        pthread_mutex_unlock(&mutex_log);

        proceso = sacar_proceso_de_new();

        mover_proceso_a_ready(proceso);
    }

}

t_proceso* sacar_proceso_de_new() // POP
{

    pthread_mutex_lock(&mutex_cola_new);
    t_proceso* proceso;
    proceso = queue_pop(cola_new);
    pthread_mutex_unlock(&mutex_cola_new);

    return proceso;
}

/* NO ESTOY SEGURA SI ESTO LO HACE EL KERNEL
void poner_proceso_en_new(t_proceso* proceso)   // PUSH 
{

    pthread_mutex_lock(&mutex_cola_new);
    queue_push(cola_new, proceso); 
    pthread_mutex_unlock(&mutex_cola_new);
    sem_post(&llegada_proceso);

    pthread_mutex_lock(&mutex_log);
    log_info(loggerScheduler, "## (%d) Se crea el proceso - Estado: NEW", proceso->pcb.pid);
    pthread_mutex_unlock(&mutex_log);

    sem_post(&llegada_proceso); //?


}
*/

void mover_proceso_a_ready(t_proceso *proceso)
{
    cambiar_estado(proceso, READY);
    
    pthread_mutex_lock(&mutex_lista_ready);
    list_add(lista_ready,(void*) proceso);
    pthread_mutex_unlock(&mutex_lista_ready);

 

    sem_post(&hay_procesos_en_ready);
}

void mover_proceso_a_exit(t_proceso* proceso){

    cambiar_estado(proceso, EXIT);
    
    pthread_mutex_lock(&mutex_lista_exit);
    list_add(lista_exit,(void*) proceso);
    pthread_mutex_unlock(&mutex_lista_exit);

 
}

