#ifndef PLANIF_MEDIANO_PLAZO_H_
#define PLANIF_MEDIANO_PLAZO_H_

#include "../planificacion/planificacion.h"

void iniciar_timer_suspension(t_proceso* proceso);
void* hilo_timer_suspension(void* arg);
void intentar_desuspender_procesos(void);

#endif