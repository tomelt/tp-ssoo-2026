#include "planif_largo_plazo.h"
#include "../planif_largo_plazo/planif_largo_plazo.h"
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


void mover_a_ready(t_proceso *proceso)
{
    cambiar_estado(proceso, READY); // loggea la transición

    if (algoritmo_actual == CMN) {
        monitor_list_add_sorted(monitor_ready, proceso, comparador_prioridad);
    } else {
        monitor_list_add(monitor_ready, proceso); // FIFO y RR: orden de llegada
    }
    sem_post(&sem_procesos_en_ready); // signal al corto plazo
}

void mover_new_a_ready(t_proceso *proceso){

    enviar_crear_proceso_a_memory(socket_memoria, proceso); // crea efectivamente el espacio de memoria
    mover_a_ready(proceso);
    
}

void mover_a_exit(t_proceso* proceso) {

    cambiar_estado(proceso, EXIT);

    pedir_fin_proceso_a_memory(proceso->pcb.pid); 

    monitor_list_add(monitor_exit, proceso);

    // Acá lógica de liberar memoria y destruir el PCB
    log_info(loggerScheduler,
        "## (%d) finalizó su ejecución con motivo de EXIT",
        proceso->pcb.pid);

    //pthread_mutex_destroy(&proceso->pcb.mutex_pcb);
   // free(proceso);  // no podemos hacer free proceso porque sino queda la lisat con un puntero void
}
