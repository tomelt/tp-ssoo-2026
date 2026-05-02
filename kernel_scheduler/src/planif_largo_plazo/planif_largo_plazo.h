#ifndef PLANIF_LARGO_PLAZO_H_
#define PLANIF_LARGO_PLAZO_H_
#include "../planificacion/planificacion.h"

void iniciar_planif_largo_plazo();
void* hilo_fn_largo_plazo(void* arg);

//de afuera?
void encolar_en_new(t_proceso* proceso);


t_proceso *sacar_de_new();
void mover_a_ready(t_proceso* proceso);
void mover_a_exit(t_proceso* proceso);

//void finalizar_proceso_ejecutando();

#endif