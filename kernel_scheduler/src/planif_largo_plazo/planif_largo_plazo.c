#include "planif_largo_plazo.h"
#include "../planif_corto_plazo/planif_corto_plazo.h" 
#include "../memory_kernel/memory_kernel.h"
#include "../planificacion/planificacion.h"

void iniciar_planif_largo_plazo(){

    pthread_create(&hilo_planif_largo_plazo,NULL,hilo_fn_largo_plazo,NULL);
    pthread_detach(hilo_planif_largo_plazo);
}

//cuando el Kernel recibe una syscall INIT_PROC o al crear el proceso inicial
void encolar_en_new(t_proceso* proceso){
    proceso->pcb.estado = NEW;

    monitor_queue_push(monitor_new, proceso);

    log_info(loggerScheduler, "## (%d) Se crea el proceso - Estado: NEW", proceso->pcb.pid);
    
    sem_post(&sem_procesos_en_new); //siganl de llegada a largo plazo
}


void* hilo_fn_largo_plazo(void* arg){  

    while(1){
        sem_wait(&sem_procesos_en_new); //espera q llegue algo

        t_proceso* proceso = sacar_de_new();
        if (proceso == NULL) continue; //para que no se bloquee

        mover_new_a_ready(proceso);
    }
    return NULL;
}


t_proceso* sacar_de_new(){
    t_proceso* proceso = monitor_queue_pop(monitor_new); 
    return proceso;
}

void mover_a_ready(t_proceso *proceso){
    switch (algoritmo_actual) {
    case FIFO:
    case RR:
        cambiar_estado(proceso, READY);
        monitor_list_add(monitor_ready, proceso);
        sem_post(&sem_procesos_en_ready);
        break;

    case CMN:
        if (proceso->prioridad >= cantidad_colas_cmn) {
            mover_a_exit_con_motivo(proceso, "PRIORIDAD_INVALIDA");
            return;
        }
        cambiar_estado(proceso, READY);
        // una cola por cada nivel de prioridad
        t_monitor_queue *cola_ready_prioridad = list_get(colas_ready_cmn, proceso->prioridad);
        monitor_queue_push(cola_ready_prioridad, proceso);

        // QUEUE_PREEMPTION=TRUE: se revisa si hay CPU ejecutando un proceso menos prioritario
        if (desalojo_entre_colas_cmn) {
            pthread_mutex_lock(&monitor_cpus->mutex);
            
            for (int i = 0; i < list_size(monitor_cpus->list); i++) {
                t_cpu *cpu = list_get(monitor_cpus->list, i);

                pthread_mutex_lock(&cpu->mutex);

                if (cpu->proceso_actual != NULL &&
                    cpu->proceso_actual->prioridad > proceso->prioridad) {
                    cpu->desalojo_por_prioridad = true;
                    cpu->pid_desalojante = proceso->pcb.pid;
                    cpu->prioridad_desalojante = proceso->prioridad;

                    pthread_mutex_unlock(&cpu->mutex);
                    pthread_mutex_unlock(&monitor_cpus->mutex);
                    
                    enviar_interrupcion_por_prioridad(cpu);


                    sem_post(&sem_procesos_en_ready);
                    return;
                }
                pthread_mutex_unlock(&cpu->mutex);
            }
            pthread_mutex_unlock(&monitor_cpus->mutex);
        }
        // Si QUEUE_PREEMPTION=FALSE, o si es TRUE pero no había CPU para desalojar
        // el proceso queda en su cola READY CMN y corto plazo debe planificarlo
        sem_post(&sem_procesos_en_ready);
        break;

    default:
    log_error(loggerScheduler, "Algoritmo de planificacion invalido al mover a READY");
    break;
    }
}

void mover_new_a_ready(t_proceso *proceso)
{
    bool creado_en_memory = enviar_crear_proceso_a_memory(socket_memoria, proceso);

    if (!creado_en_memory) {
        log_error(loggerScheduler,
                  "No se pudo crear el proceso PID %d en Kernel Memory. Se finaliza.",
                  proceso->pcb.pid);

        mover_a_exit_con_motivo(proceso, "ERROR_CREAR_PROCESO_MEMORY");
        return;
    }

    mover_a_ready(proceso);
}

void mover_a_exit(t_proceso* proceso) {
    mover_a_exit_con_motivo(proceso, "EXIT");
}

static pthread_mutex_t mutex_liberacion_exit = PTHREAD_MUTEX_INITIALIZER;
extern configValor valoresScheduler;

static void liberar_procesos_finalizados(void) {
    uint64_t ahora  = (uint64_t) time(NULL);
    uint64_t umbral = (valoresScheduler.suspensionTimeout / 1000) + 1;  

    pthread_mutex_lock(&mutex_liberacion_exit);
    while (!monitor_list_is_empty(monitor_exit)) {
        t_proceso* p = monitor_list_get(monitor_exit, 0);
        if (p == NULL || ahora <= p->timestamp_exit + umbral) break;   
        p = monitor_list_remove(monitor_exit, 0);
        log_debug(loggerScheduler,
                  "PCB del proceso finalizado %d liberado (%lu s después de su EXIT)",
                  p->pcb.pid, (unsigned long)(ahora - p->timestamp_exit));
        free(p->path_instrucciones);
        free(p);
    }
    pthread_mutex_unlock(&mutex_liberacion_exit);
}

void mover_a_exit_con_motivo(t_proceso* proceso, char* motivo) 
{ 
    if (proceso == NULL) {
        return;
    }

    liberar_procesos_finalizados();                   

    liberar_mutexes_de_proceso(proceso);

    cambiar_estado(proceso, EXIT);

    pedir_fin_proceso_a_memory(proceso->pcb.pid); 

    proceso->timestamp_exit = (uint64_t) time(NULL);

    monitor_list_add(monitor_exit, proceso);

    log_info(loggerScheduler,
        "## (%d) finalizó su ejecución con motivo de %s",
        proceso->pcb.pid,
        motivo);
}

static void mover_a_exit_por_bsod_sin_memory(t_proceso* proceso)
{
    if (proceso == NULL || proceso->pcb.estado == EXIT) {
        return;
    }

    pedir_fin_proceso_a_memory(proceso->pcb.pid);
    
    cambiar_estado(proceso, EXIT);

    log_info(loggerScheduler,
        "## (%d) finalizó su ejecución con motivo de BSOD",
        proceso->pcb.pid
    );

    monitor_list_add(monitor_exit, proceso);
}

void finalizar_todos_los_procesos_por_bsod(){ 

    // Si Kernel Memory avisa corrupcion, se finalizan todos los procesos
    // y finaliza Kernel Scheduler con motivo BSOD

    while(!monitor_queue_is_empty(monitor_new)){
        t_proceso* proceso = monitor_queue_pop(monitor_new);

        if(proceso != NULL && proceso->pcb.estado != EXIT){
            mover_a_exit_por_bsod_sin_memory(proceso);
        }
    }

    while(!monitor_list_is_empty(monitor_ready)){
        t_proceso* proceso = monitor_list_remove(monitor_ready, 0);

        if(proceso != NULL && proceso->pcb.estado != EXIT){
            mover_a_exit_por_bsod_sin_memory(proceso);
        }
    }

    if(colas_ready_cmn != NULL){
        for(uint32_t prioridad = 0; prioridad < cantidad_colas_cmn; prioridad++){
            t_monitor_queue* cola = list_get(colas_ready_cmn, prioridad);

            while(!monitor_queue_is_empty(cola)){
                t_proceso* proceso = monitor_queue_pop(cola);

                if(proceso != NULL && proceso->pcb.estado != EXIT){
                    mover_a_exit_por_bsod_sin_memory(proceso);
                }
            }
        }
    }

    while(!monitor_list_is_empty(monitor_bloq)){
        t_proceso* proceso = monitor_list_remove(monitor_bloq, 0);

        if(proceso != NULL && proceso->pcb.estado != EXIT){
            mover_a_exit_por_bsod_sin_memory(proceso);
        }
    }

    while(!monitor_list_is_empty(monitor_susp_block)){
        t_proceso* proceso = monitor_list_remove(monitor_susp_block, 0);

        if(proceso != NULL && proceso->pcb.estado != EXIT){
            mover_a_exit_por_bsod_sin_memory(proceso);
        }
    }

    while(!monitor_list_is_empty(monitor_susp_ready)){
        t_proceso* proceso = monitor_list_remove(monitor_susp_ready, 0);

        if(proceso != NULL && proceso->pcb.estado != EXIT){
            mover_a_exit_por_bsod_sin_memory(proceso);
        }
    }

    pthread_mutex_lock(&monitor_cpus->mutex);

    for(int i = 0; i < list_size(monitor_cpus->list); i++){
        t_cpu* cpu = list_get(monitor_cpus->list, i);

        pthread_mutex_lock(&cpu->mutex);

        if(cpu->proceso_actual != NULL && cpu->proceso_actual->pcb.estado != EXIT){
            t_proceso* proceso = cpu->proceso_actual;
            cpu->proceso_actual = NULL;

            pthread_mutex_unlock(&cpu->mutex);

            mover_a_exit_por_bsod_sin_memory(proceso);

            pthread_mutex_lock(&cpu->mutex);
        }

        pthread_mutex_unlock(&cpu->mutex);
    }

    pthread_mutex_unlock(&monitor_cpus->mutex);

    log_error(loggerScheduler,
        "Kernel Scheduler finaliza con motivo Blue Screen of Death (BSOD)");

    exit(EXIT_FAILURE);
}