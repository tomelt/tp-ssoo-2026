#include "planificacion.h"

t_queue *cola_new;
t_list *lista_ready;
//t_queue *cola_susp_ready; // checkpoint 3
//t_list *lista_susp_bloq; // checkpoint 3
t_list *lista_bloq;
t_list *lista_exit;

//hay que hacer struct de procesos
//t_proceso *proceso_en_exec;


//---------------- MUTEX --------------------------
pthread_mutex_t mutex_log;
pthread_mutex_t mutex_cola_new;
pthread_mutex_t mutex_lista_ready;
pthread_mutex_t mutex_lista_exit;
//pthread_mutex_t mutex_cola_susp_ready;
pthread_mutex_t mutex_lista_bloq;


//-------------- SEMAFOROS ------------------------
//sem_t grado_multiprog_lo_permite; // checkpint 3
sem_t llegada_proceso;
sem_t hay_procesos_en_ready;
//sem_t hay_procesos_en_blocked; // checkpoint 3
//sem_t hay_que_ordenar_cola_ready; // checkpoint 3
//sem_t hay_proceso_ejecutando; // checkpoint 3
//sem_t se_produjo_desalojo; // checkpoint 3


//--------------- HILOS ----------------------------
pthread_t *hilo_planif_corto_plazo;
pthread_t *hilo_planif_largo_plazo;
//pthread_t *hilo_planif_mediano_plazo; // checkpoint 3


//-------------------------------------------------------------------


void iniciar_estruct_planif()
{
    cola_new = queue_create();
    lista_ready = list_create();
    //cola_susp_ready = queue_create();
    //lista_susp_bloq = list_create();
    lista_bloq = list_create();
    lista_exit = list_create();
}


void iniciar_hilos_planif(){
    hilo_planif_corto_plazo = malloc(sizeof(pthread_t));
    hilo_planif_largo_plazo = malloc(sizeof(pthread_t));
    //hilo_planif_mediano_plazo = malloc(sizeof(pthread_t));
}


void iniciar_mutex_planif(){
    pthread_mutex_init(&mutex_cola_new,NULL);
    pthread_mutex_init(&mutex_lista_ready,NULL);
    pthread_mutex_init(&mutex_lista_bloq, NULL);
    pthread_mutex_init(&mutex_log,NULL);
}

void iniciar_semaforos_planif(){
    //un semaforo que regule el grado de multiprogram
    sem_init(&llegada_proceso,0,0);
    sem_init(&hay_procesos_en_ready,0,0);
}

void liberar_memoria_planif()
{
    //Ir agregando free/destroy

    queue_destroy(cola_new);
    list_destroy(lista_ready);
    //queue_destroy(cola_susp_ready);
    //list_destroy(lista_susp_bloq);
    list_destroy(lista_bloq);
    list_destroy(lista_exit);

    liberar_semaforos_planif();
    liberar_mutex_planif();
    liberar_hilos_planif();

}    

void liberar_mutex_planif()
{
    pthread_mutex_destroy(&mutex_log);
    pthread_mutex_destroy(&mutex_cola_new);
    pthread_mutex_destroy(&mutex_lista_ready);
    pthread_mutex_destroy(&mutex_lista_bloq);


}

void liberar_semaforos_planif()
{
    //sem grado de multiprogram
    sem_destroy(&llegada_proceso);
    sem_destroy(&hay_procesos_en_ready);

}

void liberar_hilos_planif()
{
    free(hilo_planif_corto_plazo);
    free(hilo_planif_largo_plazo);
    //free(hilo_planif_mediano_plazo);
}



///////////////////////////////////////////////
void cambiar_estado(t_proceso* proceso, t_estado_proceso nuevo_estado){
    t_estado_proceso anterior = proceso->pcb.estado;
    proceso->pcb.estado = nuevo_estado;

    pthread_mutex_lock(&mutex_log); //?
    log_info(loggerScheduler, "## (%d) Pasa del estado %s al estado %s", proceso->pcb.pid, estado_a_string(anterior), estado_a_string(nuevo_estado));
    pthread_mutex_unlock(&mutex_log);
}


char* estado_a_string(t_estado_proceso estado)
{
    switch (estado) {
        case NEW: return "NEW";
        case READY: return "READY";
        case EXEC: return "EXEC";
        case BLOCK: return "BLOCK";
        case EXIT: return "EXIT";
        default: return "DESCONOCIDO";
    }
}

void cambiar_prioridad(t_proceso* proceso ){

}


