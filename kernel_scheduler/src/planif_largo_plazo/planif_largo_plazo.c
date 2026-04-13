#include "planif_largo_plazo.h"

void iniciar_planif_largo_plazo(){
    pthread_create(hilo_planif_largo_plazo,NULL,planif_largo_plazo,NULL);
    pthread_detach(*hilo_planif_largo_plazo);
}

void planif_largo_plazo(){

    // hay que hacer struct de proceso y pcb
    t_proceso *proceso;

    while(1){

        //wait semaforo de multiprogram
        sem_wait(&llegada_proceso);

        //semaforo para el log
        pthread_mutex_lock(&mutex_log);
        log_info(loggerScheduler, "## (%d) Se crea el proceso - Estado: NEW", pid); // no se pq no conoce loggerScheduler
        pthread_mutex_unlock(&mutex_log);

        proceso = poner_proceso_en_new();

        mover_proceso_a_ready(proceso);
    }

}

t_proceso *poner_proceso_en_new()
{
    t_proceso *proceso;

    pthread_mutex_lock(&mutex_cola_new);
    proceso = (t_proceso*) queue_pop(cola_new); //no se por que no conoce cola_new
    pthread_mutex_unlock(&mutex_cola_new);

    return proceso;
}

void mover_proceso_a_ready(t_proceso *proceso)
{
    proceso->pcb->estado = READY; //falta gestionar estados

    pthread_mutex_lock(&mutex_lista_ready);
    list_add(lista_ready,(void*) proceso);
    pthread_mutex_unlock(&mutex_lista_ready);

    pthread_mutex_lock(&mutex_log);
    log_info(loggerScheduler, "## (%d) Pasa del estado %s al estado %s", pid, estado_anterior, estado_actual);
    pthread_mutex_unlock(&mutex_log);

    sem_post(&hay_procesos_en_ready);
}