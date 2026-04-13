#ifndef PLANIFICACION_H_
#define PLANIFICACION_H_
#include <stdlib.h>
#include <stdio.h>
#include <commons/collections/queue.h>
#include <commons/collections/list.h>
#include <pthread.h>
#include <commons/process.h>
#include <semaphore.h>

t_queue *cola_new;
t_list *lista_ready;
t_queue *cola_susp_ready;
t_list *lista_susp_bloq;
t_list *lista_bloq;
t_list *lista_exit;

//hay que hacer struct de procesos
//t_proceso *proceso_en_exec;

//mutex
pthread_mutex_t mutex_log;
pthread_mutex_t mutex_cola_new;
pthread_mutex_t mutex_lista_ready;
pthread_mutex_t mutex_cola_susp_ready;
pthread_mutex_t mutex_lista_bloq;

//semaforos
sem_t grado_multiprog_lo_permite;
sem_t llegada_proceso;
sem_t hay_procesos_en_ready;
sem_t hay_procesos_en_blocked;
sem_t hay_que_ordenar_cola_ready;
sem_t hay_proceso_ejecutando;
sem_t se_produjo_desalojo;

//hilos
pthread_t *hilo_planif_corto_plazo;
pthread_t *hilo_planif_largo_plazo;
pthread_t *hilo_planif_mediano_plazo;

void iniciar_semaforos_planif();
void iniciar_mutex();
void iniciar_hilos_planif();
void iniciar_estruct_planif();

void liberar_memoria_planif();
void liberar_mutex_planif();
void liberar_hilos_planif();


#endif