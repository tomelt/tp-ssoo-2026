#include "planificacion.h"

t_queue *cola_new;
t_list *lista_ready;
t_list *lista_bloq;
t_list *lista_exit;
//t_queue *cola_susp_ready; // checkpoint 3
//t_list *lista_susp_bloq; // checkpoint 3

//hay que hacer struct de procesos
//t_proceso *proceso_en_exec;


//---------------- MUTEX --------------------------
pthread_mutex_t mutex_log = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_cola_new = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_lista_ready = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_lista_bloq = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_lista_exit = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_lista_cpus = PTHREAD_MUTEX_INITIALIZER;
//pthread_mutex_t mutex_cola_susp_ready;

//-------------- SEMAFOROS ------------------------
sem_t sem_llegada_a_new;
sem_t sem_hay_en_ready;
sem_t sem_cpu_disponible;
//sem_t hay_procesos_en_blocked; // checkpoint 3
//sem_t hay_que_ordenar_cola_ready; // checkpoint 3
//sem_t hay_proceso_ejecutando; // checkpoint 3
//sem_t se_produjo_desalojo; // checkpoint 3
//sem_t grado_multiprog_lo_permite; // checkpint 3


//--------------- HILOS ----------------------------
pthread_t *hilo_corto_plazo;
pthread_t *hilo_largo_plazo;
//pthread_t *hilo_planif_mediano_plazo; // checkpoint 3

//CPUs
t_list* lista_cpus; // para atender las cpus

//-------------------------------------------------------------------

void iniciar_estruct_planif()
{
    monitor_new   = monitor_queue_create();
    monitor_ready = monitor_list_create();
    monitor_bloq  = monitor_list_create();
    monitor_exit  = monitor_list_create();
    monitor_cpus  = monitor_list_create();
    /*
    cola_new = queue_create();
    lista_ready = list_create();
    lista_bloq = list_create();
    lista_exit = list_create();
    lista_cpus = list_create();
    */
    //cola_susp_ready = queue_create();
    //lista_susp_bloq = list_create();
}


void iniciar_hilos_planif(){
    hilo_planif_corto_plazo = malloc(sizeof(pthread_t));
    hilo_planif_largo_plazo = malloc(sizeof(pthread_t));
    //hilo_planif_mediano_plazo = malloc(sizeof(pthread_t));
}

/*
void iniciar_mutex_planif() {
    pthread_mutex_init(&mutex_log,          NULL);
    pthread_mutex_init(&mutex_cola_new,     NULL);
    pthread_mutex_init(&mutex_lista_ready,  NULL);
    pthread_mutex_init(&mutex_lista_bloq,   NULL);
    pthread_mutex_init(&mutex_lista_exit,   NULL);
    pthread_mutex_init(&mutex_lista_cpus,   NULL);
}
*/

void iniciar_semaforos_planif() {
    sem_init(&sem_llegada_a_new,  0, 0);
    sem_init(&sem_hay_en_ready,   0, 0);
    sem_init(&sem_cpu_disponible, 0, 0);
}

void liberar_memoria_planif()
{
    //Ir agregando free/destroy
    monitor_queue_destroy(monitor_new);
    monitor_list_destroy(monitor_ready);
    monitor_list_destroy(monitor_bloq);
    monitor_list_destroy(monitor_exit);
    monitor_list_destroy(monitor_cpus);

    /*
    queue_destroy(cola_new);
    list_destroy(lista_ready);
    list_destroy(lista_bloq);
    list_destroy(lista_exit);
    list_destroy(lista_cpus);
    */
    //queue_destroy(cola_susp_ready);
    //list_destroy(lista_susp_bloq);

    liberar_semaforos_planif();
    liberar_mutex_planif();
    liberar_hilos_planif();

}    

/*
void liberar_mutex_planif() {
    pthread_mutex_destroy(&mutex_log);
    pthread_mutex_destroy(&mutex_cola_new);
    pthread_mutex_destroy(&mutex_lista_ready);
    pthread_mutex_destroy(&mutex_lista_bloq);
    pthread_mutex_destroy(&mutex_lista_exit);
    pthread_mutex_destroy(&mutex_lista_cpus);
}
*/

void liberar_semaforos_planif() {
    sem_destroy(&sem_llegada_a_new);
    sem_destroy(&sem_hay_en_ready);
    sem_destroy(&sem_cpu_disponible);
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

    log_info(loggerScheduler, 
            "## (%d) Pasa del estado %s al estado %s", 
            proceso->pcb.pid, 
            estado_a_string(anterior), 
            estado_a_string(nuevo_estado));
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

static uint32_t pid_counter = 0;
static pthread_mutex_t mutex_pid = PTHREAD_MUTEX_INITIALIZER;

t_pcb* crear_proceso(uint32_t prioridad) {

    t_pcb* proceso = malloc(sizeof(t_pcb));

    pthread_mutex_lock(&mutex_pid);
    proceso->pid = pid_counter++;
    pthread_mutex_unlock(&mutex_pid);

    proceso->pc = 0;
    proceso->estado = NEW;
    proceso->prioridad = prioridad;
    pthread_mutex_init(&proceso->mutex_pcb, NULL);

    return proceso;
}
