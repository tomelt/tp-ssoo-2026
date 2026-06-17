#ifndef PLANIFICACION_H_
#define PLANIFICACION_H_

#include <stdlib.h>
#include <stdio.h>
#include <semaphore.h>
#include <pthread.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include <commons/collections/queue.h>
#include <commons/collections/list.h>
#include <commons/process.h>
#include <commons/log.h>

#include <monitor/monitor.h>


/* ===== LOGGER ===== */
extern t_log *loggerScheduler;

/* ===== MONITORES ===== */
extern t_monitor_queue* monitor_new;
extern t_monitor_list*  monitor_ready;
extern t_monitor_list*  monitor_bloq;
extern t_monitor_list*  monitor_exit;
extern t_monitor_list*  monitor_cpus;
//extern t_monitor_list* monitor_ios;


/* ===== SEMAFOROS ===== */
extern sem_t sem_procesos_en_new;
extern sem_t sem_procesos_en_ready;
extern sem_t sem_cpu_disponible;

/* ===== HILOS PLANIFICADORES ===== */
extern pthread_t hilo_planif_corto_plazo;
extern pthread_t hilo_planif_largo_plazo;

/* ===== ESTADOS ===== */
typedef enum
{
    NEW = 0,
    READY,
    EXEC,
    BLOCK,
    EXIT,
    CANTIDAD_ESTADOS
} t_estado_proceso;

/* ===== PCB & PROCESO ===== */
typedef struct
{
    uint32_t pid; // id
    uint32_t pc;  // proxima instruccion
    t_estado_proceso estado;
} t_pcb;

typedef struct
{
    t_pcb pcb;
    uint32_t prioridad;
    uint32_t prioridad_original;
    char *path_instrucciones;

    uint32_t tiempo_sleep_io;          // para SLEEP.
    uint32_t direccion_logica_io;   // para STDIN y STDOUT.
    uint32_t tamanio_io;            // para STDIN y STDOUT.
} t_proceso;
typedef struct
{
    char* tipo; // SLEEP STDIN STDOUT
    int fd;
    bool ocupada;
    t_proceso* proceso_actual;
    t_queue* cola_bloqueados; 
    pthread_mutex_t mutex;

} t_io;

// IOs
extern t_io* io_sleep;
extern t_io* io_stdin;
extern t_io* io_stdout;

/* ===== MONITORES ===== */
extern t_monitor_queue* monitor_new;
extern t_monitor_list*  monitor_ready;
extern t_monitor_list*  monitor_bloq;
extern t_monitor_list*  monitor_exit;
extern t_monitor_list*  monitor_cpus;
//extern t_monitor_list* monitor_ios;


/* ===== SEMAFOROS ===== */
extern sem_t sem_procesos_en_new;
extern sem_t sem_procesos_en_ready;
extern sem_t sem_cpu_disponible;

/* ===== HILOS PLANIFICADORES ===== */
extern pthread_t hilo_planif_corto_plazo;
extern pthread_t hilo_planif_largo_plazo;


/* ===== CPU & IO ===== */
typedef struct
{
    int fd_dispatch;  // socket por donde le mandamos procesos a ejecutar
    int fd_interrupt; // socket por donde le mandamos interrupciones
    uint32_t id;
    t_proceso *proceso_actual; // NULL si la CPU está libre
    pthread_mutex_t mutex;
    bool conectada;
} t_cpu;

/* ===== IO GLOBALES ===== */
extern t_io* io_sleep;
extern t_io* io_stdin;
extern t_io* io_stdout; 

// Administrar bloqueo y mutex
typedef struct {
    char*      nombre;
    t_proceso* duenio;          // NULL si esta disponible
    t_queue*   cola_esperando;  // procesos bloqueados esperando este mutex
    pthread_mutex_t mutex;      // para proteger esta estructura
} t_mutex_so;

extern t_monitor_list* monitor_mutexes;

t_mutex_so* buscar_mutex_por_nombre(char* nombre);
void        mutex_create(char* nombre, t_cpu* cpu);
void        mutex_lock  (char* nombre, t_cpu* cpu);
void        mutex_unlock(char* nombre, t_cpu* cpu);

/* ===== INICIALIZACION ===== */
void iniciar_estruct_planif();
void iniciar_semaforos_planif();
void inicializar_ios();
// void iniciar_hilos_planif();
// void iniciar_mutex_planif();

/* ===== LIBERACION ===== */
void liberar_memoria_planif();
void liberar_semaforos_planif();
// void liberar_hilos_planif();
// void liberar_mutex_planif();

/* ===== ESTADO/PROCESOS ===== */
void cambiar_estado(t_proceso *proceso, t_estado_proceso nuevo_estado);
char *estado_a_string(t_estado_proceso estado);
t_proceso *crear_proceso(uint32_t prioridad, char *path_instrucciones);
void cargar_algoritmo_planificacion();
void cambiar_prioridad(t_proceso* proceso, uint32_t nueva_prioridad);
bool comparador_prioridad(void* a, void* b);
void reordenar_proceso_en_ready(t_proceso* proceso);

/* ===== CPU ===== */
void registrar_cpu_dispatch(uint32_t id_cpu, int socket_dispatch);
void registrar_cpu_interrupt(uint32_t id_cpu, int socket_interrupt);
t_cpu *buscar_cpu_por_socket_dispatch(int socket_dispatch);
t_cpu* buscar_cpu_por_id(uint32_t id_cpu);
t_cpu* crear_cpu(uint32_t id_cpu);


/* ===== IO ===== */
void registrar_io(char *nombre_io, int socket_io);
t_io *buscar_io_por_socket(int socket_io);
t_io* buscar_io_por_tipo(char* tipo);
t_io* crear_io(char* nombre_io, int socket_io);
void destruir_io(t_io* io);

#endif