#ifndef PLANIF_MEDIANO_PLAZO_H_
#define PLANIF_MEDIANO_PLAZO_H_

#include "../planificacion/planificacion.h"

extern pthread_mutex_t mutex_salida_de_block;

void iniciar_timer_suspension(t_proceso* proceso);
void* hilo_timer_suspension(void* arg);
void intentar_desuspender_procesos(void);
void agregar_a_susp_ready_ordenado(t_proceso* proceso);

#endif