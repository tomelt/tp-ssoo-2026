#include "planificacion.h"

void iniciar_estruct_planif()
{
    cola_new = queue_create();
    lista_ready = list_create();
    cola_susp_ready = queue_create();
    lista_susp_bloq = list_create();
    lista_bloq = list_create();
    lista_exit = list_create();
}

void iniciar_hilos_planif(){
    hilo_planif_corto_plazo = malloc(sizeof(pthread_t));
    hilo_planif_largo_plazo = malloc(sizeof(pthread_t));
    hilo_planif_mediano_plazo = malloc(sizeof(pthread_t));
}

void iniciar_mutex_planif(){
    pthread_mutex_init(&mutex_cola_new,NULL);
    pthread_mutex_init(&mutex_lista_ready,NULL);
    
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
    queue_destroy(cola_susp_ready);
    list_destroy(lista_susp_bloq);
    list_destroy(lista_bloq);
    list_destroy(lista_exit);

    liberar_semaforos_planif();
    liberar_mutex_planif();
    liberar_hilos_planif();

}    

void liberar_mutex(_planif)
{
    pthread_mutex_destroy(&mutex_log);
    pthread_mutex_destroy(&mutex_cola_new);
    pthread_mutex_destroy(&mutex_lista_ready);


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
    free(hilo_planif_mediano_plazo);
}