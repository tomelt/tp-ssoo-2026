#ifndef PLANIF_LARGO_PLAZO_H_
#define PLANIF_LARGO_PLAZO_H_
#include "../planificacion/planificacion.h"

void iniciar_planif_largo_plazo();
void *planif_largo_plazo();


void poner_proceso_en_new(t_proceso* proceso);
t_proceso *sacar_proceso_de_new();

void mover_proceso_a_ready(t_proceso* proceso);
void mover_proceso_a_exit(t_proceso* proceso);

void finalizar_proceso_ejecutando();

#endif