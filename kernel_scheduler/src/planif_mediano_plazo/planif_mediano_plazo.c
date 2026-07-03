#include "planif_mediano_plazo.h"
#include "../cargarConfig/cargarConfig.h"
#include "../memory_kernel/memory_kernel.h"
#include "../planif_largo_plazo/planif_largo_plazo.h"
#include <unistd.h>

void iniciar_timer_suspension(t_proceso* proceso)
{
    pthread_t hilo;
    pthread_create(&hilo, NULL, hilo_timer_suspension, proceso);
    pthread_detach(hilo);
}

void* hilo_timer_suspension(void* arg)
{
    t_proceso* proceso = (t_proceso*) arg;

    usleep(valoresScheduler.suspensionTimeout * 1000);

    if (proceso->pcb.estado == BLOCK) {
        bool ok = pedir_suspension_a_memory(proceso);

        if (ok && proceso->pcb.estado == BLOCK) {

            pthread_mutex_lock(&monitor_bloq->mutex);
            list_remove_element(monitor_bloq->list, proceso);
            pthread_mutex_unlock(&monitor_bloq->mutex);

            cambiar_estado(proceso, SUSP_BLOCK);

            log_info(
                loggerScheduler,
                "## (%d) Pasa del estado BLOCK al estado SUSP_BLOCK",
                proceso->pcb.pid
            );
        }
    }

    return NULL;
}

void intentar_desuspender_procesos(void)
{
    while (!monitor_list_is_empty(monitor_susp_ready)) {
        t_proceso* proceso = monitor_list_remove(monitor_susp_ready, 0);

        bool ok = pedir_desuspension_a_memory(proceso);

        if (ok) {
            mover_a_ready(proceso);
        } else {
            monitor_list_add(monitor_susp_ready, proceso);
            break;
        }
    }
}