#include "planif_largo_plazo.h"

extern t_log* loggerScheduler;


void iniciar_planif_largo_plazo(){
    pthread_create(&hilo_largo_plazo,NULL,hilo_fn_largo_plazo,NULL);
    pthread_detach(hilo_largo_plazo);
}

//cuando el Kernel recibe una syscall INIT_PROC o al crear el proceso inicial
void encolar_en_new(t_proceso* proceso){
    proceso->pcb.estado = NEW;

    monitor_queue_push(monitor_new, proceso);
    /*
    pthread_mutex_lock(&mutex_cola_new);
    queue_push(cola_new, proceso);
    pthread_mutex_unlock(&mutex_cola_new);
    */

    log_info(loggerScheduler,
            "## (%d) Se crea el proceso - Estado: NEW",
            proceso->pcb.pid);
    
    sem_post(&sem_llegada_a_new); //siganl de llegada a largo plazo
}

void* hilo_fn_largo_plazo(void* arg){

    while(1){
        sem_wait(&sem_llegada_a_new); //espera q llegue algo

        t_proceso* proceso = sacar_de_new();
        if (proceso == NULL) continue //para que no se bloquee

        mover_a_ready(proceso);
    }
    return NULL;
}

t_proceso* sacar_de_new(){

    t_proceso* proceso = monitor_queue_pop(monitor_new);
    /*
    pthread_mutex_lock(&mutex_cola_new);
    t_proceso* proceso = queue_pop(cola_new);
    pthread_mutex_unlock(&mutex_cola_new);
    */
    return proceso;
}

void mover_a_ready(t_proceso* proceso) {

    cambiar_estado(proceso, READY);     // loggea la transición

    monitor_list_add(monitor_ready, proceso);
    /*
    pthread_mutex_lock(&mutex_lista_ready);
    list_add(lista_ready, proceso);
    pthread_mutex_unlock(&mutex_lista_ready);
    */

    sem_post(&sem_hay_en_ready); //signal al corto plazo
}

void mover_a_exit(t_proceso* proceso) {

    cambiar_estado(proceso, EXIT);

    monitor_list_add(monitor_exit, proceso);
    /*
    pthread_mutex_lock(&mutex_lista_exit);
    list_add(lista_exit, proceso);
    pthread_mutex_unlock(&mutex_lista_exit);
    */

    // Acá lógica de liberar memoria y destruir el PCB
    log_info(loggerScheduler,
        "## (%d) finalizó su ejecución con motivo de EXIT",
        proceso->pcb.pid);

    pthread_mutex_destroy(&proceso->pcb.mutex_pcb);
    free(proceso);
}
