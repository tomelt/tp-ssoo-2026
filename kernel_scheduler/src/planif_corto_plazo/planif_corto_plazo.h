#ifndef PLANIF_CORTO_PLAZO_H_
#define PLANIF_CORTO_PLAZO_H_
#include "../planificacion/planificacion.h"


typedef enum{
    FIFO,
    RR
}t_algoritmo_planif;



void iniciar_planif_corto_plazo();
void *planif_corto_plazo();

void mover_proceso_a_exec(t_proceso* proceso);
t_proceso* sacar_proceso_de_ready();

#endif
