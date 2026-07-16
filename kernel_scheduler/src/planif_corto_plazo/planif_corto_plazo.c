#include "planif_corto_plazo.h"
#include "../planif_largo_plazo/planif_largo_plazo.h"
#include <unistd.h>
#include <commons/collections/list.h>
t_algoritmo_planif algoritmo_actual;
uint32_t quantum_ms;
typedef struct {
    t_cpu* cpu;
    uint32_t pid;
    uint32_t quantum_id;
} t_timer_quantum_args;

pthread_mutex_t mutex_compactacion = PTHREAD_MUTEX_INITIALIZER;
sem_t sem_desalojo_compactacion;
bool compactacion_en_progreso = false;
pthread_cond_t cond_fin_compactacion = PTHREAD_COND_INITIALIZER;  

char** algoritmos_colas_cmn = NULL; // QUEUES_ALGORITHMS
uint32_t cantidad_colas_cmn = 0; // cantidad de elementos de QUEUES_ALGORITHMS
bool desalojo_entre_colas_cmn = false; // TRUE/FALSE de QUEUE_PREEMPTION

void iniciar_planif_corto_plazo(){
    pthread_create(&hilo_planif_corto_plazo, NULL, hilo_fn_corto_plazo,NULL);
    pthread_detach(hilo_planif_corto_plazo);
}

void* hilo_fn_corto_plazo(void* arg){

    while (1)
    {
        sem_wait(&sem_procesos_en_ready);
        sem_wait(&sem_cpu_disponible);

        pthread_mutex_lock(&mutex_compactacion);
        while (compactacion_en_progreso) {
            pthread_cond_wait(&cond_fin_compactacion, &mutex_compactacion);
        }
        pthread_mutex_unlock(&mutex_compactacion);

        t_cpu* cpu = obtener_cpu_libre();

        if (cpu == NULL) {
            log_error(loggerScheduler,"no hay CPU libre");
            sem_post(&sem_procesos_en_ready);
            continue;
        }

        t_proceso* proceso = sacar_de_ready();
        if(proceso == NULL){
            sem_post(&sem_cpu_disponible);
            continue;
        }

        mover_a_exec(proceso, cpu);

    }

    return NULL;
    
}

void mover_a_exec(t_proceso* proceso, t_cpu* cpu){

    cambiar_estado(proceso, EXEC);

    pthread_mutex_lock(&cpu->mutex);
    cpu->proceso_actual = proceso;
    cpu->desalojo_por_prioridad = false;
    cpu->pid_desalojante = 0;
    cpu->prioridad_desalojante = 0;
    pthread_mutex_unlock(&cpu->mutex);


    enviar_dispatch_a_cpu(cpu, proceso);

    log_info(loggerScheduler,
        "Proceso %d enviado a CPU %d",
        proceso->pcb.pid, cpu->id);

    switch (algoritmo_actual)
    {
    case FIFO:
        //no hace nada
        break;

    case RR:
        iniciar_timer_quantum(cpu); 
        break;

    case CMN:
        //Si la cola usa RR se activa quantum
        //Si usa FIFO no se activa timer
        if(proceso->prioridad < cantidad_colas_cmn &&
           strcmp(algoritmos_colas_cmn[proceso->prioridad], "RR") == 0){
            iniciar_timer_quantum(cpu);
        }
        break;
    
    default:
        break;
    }

}

void iniciar_timer_quantum(t_cpu* cpu) { 
    //un hilo timer para no bloquear el planificador corto
    pthread_mutex_lock(&cpu->mutex);

    if (cpu->proceso_actual == NULL) {
        pthread_mutex_unlock(&cpu->mutex);
        return;
    }

    // Cada vez que se inicia un timer, se crea un nuevo id de quantum
    // Si el proceso sale de EXEC y luego vuelve el id cambia
    cpu->quantum_id_actual++;

    t_timer_quantum_args* args = malloc(sizeof(t_timer_quantum_args));
    args->cpu = cpu;
    args->pid = cpu->proceso_actual->pcb.pid;
    args->quantum_id = cpu->quantum_id_actual;

    pthread_mutex_unlock(&cpu->mutex);

    pthread_t timer;
    pthread_create(&timer, NULL, hilo_timer_quantum, args);
    pthread_detach(timer);
}

void* hilo_timer_quantum(void* arg) { 

    t_timer_quantum_args* args = (t_timer_quantum_args*) arg;

    usleep(quantum_ms * 1000); 

    pthread_mutex_lock(&args->cpu->mutex);

    bool debe_interrumpir =
        args->cpu->proceso_actual != NULL &&
        args->cpu->proceso_actual->pcb.pid == args->pid &&
        args->cpu->quantum_id_actual == args->quantum_id;

    pthread_mutex_unlock(&args->cpu->mutex);

    if (debe_interrumpir) {
        enviar_interrupcion_fin_quantum(args->cpu, args->pid, args->quantum_id);
    }

    free(args);
    return NULL;
}

void desalojar_proceso_cpu(t_cpu* cpu){  //cuando cpu confirma FIN DE QUANTUM o PRIORIDAAD

    pthread_mutex_lock(&cpu->mutex);
    t_proceso* proceso = cpu->proceso_actual;


    bool fue_desalojo_por_prioridad = cpu->desalojo_por_prioridad;
    uint32_t pid_desalojante = cpu->pid_desalojante;
    uint32_t prioridad_desalojante = cpu->prioridad_desalojante; 


    cpu->proceso_actual = NULL; // la cpu deja de ejecutar ese proceso

    cpu->desalojo_por_prioridad = false; 
    cpu->pid_desalojante = 0; 
    cpu->prioridad_desalojante = 0; 

    pthread_mutex_unlock(&cpu->mutex);

    if (proceso == NULL) {
        sem_post(&sem_cpu_disponible);
        return;
    }

    pthread_mutex_lock(&mutex_compactacion);
    bool fue_desalojo_por_compactacion = compactacion_en_progreso;
    pthread_mutex_unlock(&mutex_compactacion);

    if (fue_desalojo_por_compactacion) {
        mover_a_ready_principio_por_compactacion(proceso);
        sem_post(&sem_cpu_disponible);
        sem_post(&sem_desalojo_compactacion);
        return;
    }

    if(fue_desalojo_por_prioridad){
        log_info(loggerScheduler,
            "## (%d) Prioridad: %d - Desalojado por cola más prioritaria por el proceso %d con prioridad %d",
            proceso->pcb.pid,
            proceso->prioridad,
            pid_desalojante,
            prioridad_desalojante);
    }else
    {
        log_info(loggerScheduler, 
            "## (%d) - Desalojado por fin de quantum", 
            proceso->pcb.pid);
    }

    mover_a_ready(proceso);
    sem_post(&sem_cpu_disponible);
}


t_proceso* sacar_de_ready(){
    switch (algoritmo_actual){
    case FIFO:
    case RR:
        if (monitor_list_is_empty(monitor_ready)) {
            return NULL;
        }
        return monitor_list_remove(monitor_ready, 0);

    case CMN: 
        // se recorre desde prioridad 0 hasta la última
        // la primera cola no vacia contiene el proximo proceso a ejecutar
        for(uint32_t prioridad = 0; prioridad < cantidad_colas_cmn; prioridad++){
            t_monitor_queue* cola = list_get(colas_ready_cmn, prioridad);

            if(!monitor_queue_is_empty(cola)){
                return monitor_queue_pop(cola);
            }
        }

        return NULL;

    default:
        return NULL;
    }
}

void mover_a_ready_principio_por_compactacion(t_proceso* proceso)
{
    cambiar_estado(proceso, READY);

    switch (algoritmo_actual) {
        case FIFO:
        case RR:
            pthread_mutex_lock(&monitor_ready->mutex);
            list_add_in_index(monitor_ready->list, 0, proceso);
            pthread_mutex_unlock(&monitor_ready->mutex);

            sem_post(&sem_procesos_en_ready);
            break;

        case CMN:
            if (proceso->prioridad >= cantidad_colas_cmn) {
                mover_a_exit_con_motivo(proceso, "PRIORIDAD_INVALIDA");
                return;
            }

            t_monitor_queue* cola = list_get(colas_ready_cmn, proceso->prioridad);

            pthread_mutex_lock(&cola->mutex);
            list_add_in_index(cola->queue->elements, 0, proceso);
            pthread_mutex_unlock(&cola->mutex);

            sem_post(&sem_procesos_en_ready);
            break;

        default:
            log_error(loggerScheduler, "Algoritmo inválido al reencolar por compactación");
            break;
    }
}

t_cpu* obtener_cpu_libre() {
    t_cpu* libre = NULL;
    
    pthread_mutex_lock(&monitor_cpus->mutex);
        for (int i = 0; i < list_size(monitor_cpus->list); i++) {
            t_cpu* cpu = list_get(monitor_cpus->list, i);

            pthread_mutex_lock(&cpu->mutex);

                if (cpu->conectada &&
                    cpu->proceso_actual == NULL &&
                    cpu->fd_dispatch != -1 &&
                    cpu->fd_interrupt != -1) {
                    libre = cpu;
                    pthread_mutex_unlock(&cpu->mutex);
                    break;
                }
            pthread_mutex_unlock(&cpu->mutex);
        }
    pthread_mutex_unlock(&monitor_cpus->mutex);
    
    return libre;
}



void liberar_cpu(t_cpu* cpu){
    pthread_mutex_lock(&cpu->mutex);

    cpu->proceso_actual = NULL; // Libero cpu

    pthread_mutex_unlock(&cpu->mutex);
    sem_post(&sem_cpu_disponible);
}

int enviar_interrupcion_a_cpus_por_compactacion(t_cpu* cpu_excluida)
{
    int cantidad_interrumpidas = 0;

    pthread_mutex_lock(&monitor_cpus->mutex);

    for (int i = 0; i < list_size(monitor_cpus->list); i++) {
        t_cpu* cpu = list_get(monitor_cpus->list, i);

        if (cpu == cpu_excluida) {
            continue;
        }

        pthread_mutex_lock(&cpu->mutex);

        bool esta_ejecutando =
            cpu->conectada &&
            cpu->fd_interrupt != -1 &&
            cpu->proceso_actual != NULL;

        pthread_mutex_unlock(&cpu->mutex);

        if (esta_ejecutando) {
            enviar_interrupcion_compactacion(cpu);
            cantidad_interrumpidas++;
        }
    }

    pthread_mutex_unlock(&monitor_cpus->mutex);

    return cantidad_interrumpidas;
}

void confirmar_cpu_liberada_por_compactacion(void)
{
    pthread_mutex_lock(&mutex_compactacion);
    bool esta_compactando = compactacion_en_progreso;
    pthread_mutex_unlock(&mutex_compactacion);

    if (esta_compactando) {
        sem_post(&sem_desalojo_compactacion);
    }
}

