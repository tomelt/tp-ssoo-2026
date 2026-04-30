#include "planif_corto_plazo.h"

void iniciar_planif_corto_plazo(){
    pthread_create(hilo_planif_corto_plazo, NULL, planif_corto_plazo,NULL);
    pthread_detach(*hilo_planif_corto_plazo);
}

void* planif_corto_plazo(){

    while (1)
    {
        sem_wait(&hay_procesos_en_ready);

        t_proceso* proceso = sacar_proceso_de_ready(proceso);

        mover_proceso_a_exec(proceso);

        //...
    }
    
}

void mover_proceso_a_exec(t_proceso* proceso){

    cambiar_estado(proceso, EXEC);
    // envio a la cpu el pid (?) 

}

void desalojar_por_fin_de_quantum(t_proceso* proceso){

    pthread_mutex_lock(&mutex_log);
    log_info(loggerScheduler, "## (%d) - Desalojado por fin de quantum", proceso->pcb.pid);
    pthread_mutex_unlock(&mutex_log);

    mover_proceso_a_ready(proceso); 

}

t_proceso* sacar_proceso_de_ready(){
    
    pthread_mutex_lock(&mutex_lista_ready);
    t_proceso* proceso;
    proceso = list_remove(lista_ready, 0);
    pthread_mutex_unlock(&mutex_lista_ready);

    return proceso; 


}