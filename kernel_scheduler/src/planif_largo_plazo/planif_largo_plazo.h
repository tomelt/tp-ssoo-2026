#ifndef PLANIF_LARGO_PLAZO_H_
#define PLANIF_LARGO_PLAZO_H_
#include "main.c"
#include "utils/planificacion/planificacion.h"

void iniciar_planif_largo_plazo();
void *planif_largo_plazo();

//falta struct de proceso para t_proceso
t_proceso *poner_proceso_en_new();
void mover_proceso_a_ready(t_proceso *);
void mover_proceso_a_exit();
void finalizar_proceso_ejecutando();

#endif