#include "planif_mediano_plazo.h"
#include "../cargarConfig/cargarConfig.h"
#include "../memory_kernel/memory_kernel.h"
#include "../planif_largo_plazo/planif_largo_plazo.h"
#include <unistd.h>
#include <commons/temporal.h>
#include <time.h>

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

            proceso->timestamp_suspension = time(NULL);

            cambiar_estado(proceso, SUSP_BLOCK);
            monitor_list_add(monitor_susp_block, proceso);

            log_info(
                loggerScheduler,
                "## (%d) Pasa del estado BLOCK al estado SUSP_BLOCK",
                proceso->pcb.pid
            );
        }
    }

    return NULL;
}

static bool comparar_susp_ready(void* a, void* b)
{
    t_proceso* pa = (t_proceso*) a;
    t_proceso* pb = (t_proceso*) b;

    if (pa->prioridad != pb->prioridad) {
        return pa->prioridad < pb->prioridad;
    }

    return pa->timestamp_suspension < pb->timestamp_suspension;
}

void agregar_a_susp_ready_ordenado(t_proceso* proceso)
{
    monitor_list_add_sorted(monitor_susp_ready, proceso, comparar_susp_ready);
}

void intentar_desuspender_procesos(void)
{
    while (1) {
        pthread_mutex_lock(&monitor_susp_ready->mutex);

        if (list_is_empty(monitor_susp_ready->list)) {
            pthread_mutex_unlock(&monitor_susp_ready->mutex);
            return;
        }

        list_sort(monitor_susp_ready->list, comparar_susp_ready);

        t_proceso* proceso = list_remove(monitor_susp_ready->list, 0);

        pthread_mutex_unlock(&monitor_susp_ready->mutex);

        bool ok = pedir_desuspension_a_memory(proceso);

        if (ok) {
            mover_a_ready(proceso);
        } else {
            agregar_a_susp_ready_ordenado(proceso);
            break;
        }
    }
}