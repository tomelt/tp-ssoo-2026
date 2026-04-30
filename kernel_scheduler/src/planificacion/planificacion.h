#ifndef PLANIFICACION_H_
#define PLANIFICACION_H_
#include <stdlib.h>
#include <stdio.h>
#include <commons/collections/queue.h>
#include <commons/collections/list.h>
#include <pthread.h>
#include <commons/process.h>
#include <semaphore.h>
#include <stdint.h>
#include <commons/log.h>

extern t_log* loggerScheduler;
extern t_queue *cola_new;
extern t_list *lista_ready;
extern t_list *lista_bloq;
extern t_list *lista_exit;

extern pthread_mutex_t mutex_log;
extern pthread_mutex_t mutex_cola_new;
extern pthread_mutex_t mutex_lista_ready;
extern pthread_mutex_t mutex_lista_bloq;
extern pthread_mutex_t mutex_lista_exit;

extern sem_t llegada_proceso;
extern sem_t hay_procesos_en_ready;

extern pthread_t *hilo_planif_corto_plazo;
extern pthread_t *hilo_planif_largo_plazo;

// luego para el checkpoint 3 le agregamos SUSP BLOCK Y SUSP READY
typedef enum{
    NEW,
    READY,
    EXEC,
    BLOCK,
    EXIT,
}t_estado_proceso;


typedef struct{
    uint32_t pid;
    uint32_t pc;
    t_estado_proceso estado;
}t_pcb;

typedef struct {
    t_pcb pcb;
    uint32_t prioridad;
}t_proceso; // deberia tener algo mas?




void iniciar_semaforos_planif();
void iniciar_mutex_planif();
void iniciar_hilos_planif();
void iniciar_estruct_planif();

void liberar_memoria_planif();
void liberar_mutex_planif();
void liberar_hilos_planif();
void liberar_semaforos_planif();


//
void cambiar_estado(t_proceso* proceso, t_estado_proceso nuevo_estado);
char* estado_a_string(t_estado_proceso estado);
#endif