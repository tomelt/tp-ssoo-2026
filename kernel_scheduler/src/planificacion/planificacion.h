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
#include <monitor/monitor.h>

extern t_log* loggerScheduler;

extern t_monitor_queue* monitor_new;
extern t_monitor_list*  monitor_ready;
extern t_monitor_list*  monitor_bloq;
extern t_monitor_list*  monitor_exit;
extern t_monitor_list*  monitor_cpus;

/* LOS MONITORES REEMPLAZAN ESTO
extern t_queue *cola_new;
extern t_list *lista_ready;
extern t_list *lista_bloq;
extern t_list *lista_exit;

extern pthread_mutex_t mutex_cola_new;
extern pthread_mutex_t mutex_lista_ready;
extern pthread_mutex_t mutex_lista_bloq;
extern pthread_mutex_t mutex_lista_exit;
*/

extern pthread_mutex_t mutex_log; //no se si es necesario pq me parece q los logs ya tienen mutex de por si

extern sem_t sem_llegada_a_new;
extern sem_t sem_hay_en_ready;
extern sem_t sem_cpu_disponible;
extern sem_t llegada_proceso;
extern sem_t hay_procesos_en_ready;

extern pthread_t *hilo_corto_plazo;
extern pthread_t *hilo_largo_plazo;

static uint32_t pid_counter = 0;
static pthread_mutex_t mutex_pid = PTHREAD_MUTEX_INITIALIZER;


// luego para el checkpoint 3 le agregamos SUSP BLOCK Y SUSP READY

//ESTADOS
typedef enum{
    NEW = 0,
    READY,
    EXEC,
    BLOCK,
    EXIT,
    CANTIDAD_ESTADOS  
}t_estado_proceso;

//PCB
typedef struct{
    uint32_t pid;
    uint32_t pc;
    t_estado_proceso estado;
    pthread_mutex_t mutex_pcb; 
}t_pcb;


//PROCESO
typedef struct {
    t_pcb pcb;
    uint32_t prioridad;
}t_proceso; // deberia tener algo mas?


// CONECTAR CPU
typedef struct {
    int      fd_dispatch;    // socket por donde le mandamos procesos
    int      fd_interrupt;   // socket por donde le mandamos interrupciones
    uint32_t id;
    t_proceso* proceso_actual;  // NULL si está libre
    pthread_mutex_t mutex;
} t_cpu;

extern t_list*         lista_cpus;
extern pthread_mutex_t mutex_lista_cpus;

//INICIALIZAR
void iniciar_estruct_planif();
void iniciar_mutex_planif();
void iniciar_semaforos_planif();
void iniciar_hilos_planif();

//LIBERACION
void liberar_memoria_planif();
void liberar_mutex_planif();
void liberar_semaforos_planif();
void liberar_hilos_planif();



void cambiar_estado(t_proceso* proceso, t_estado_proceso nuevo_estado);
char* estado_a_string(t_estado_proceso estado);
t_pcb* crear_proceso(uint32_t prioridad);
#endif