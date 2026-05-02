#ifndef PLANIF_CORTO_PLAZO_H_
#define PLANIF_CORTO_PLAZO_H_
#include "../planificacion/planificacion.h"


typedef enum{
    FIFO,
    RR
}t_algoritmo_planif;

extern t_algoritmo_planif algoritmo_actual;
extern uint32_t quantum; // para RR

void iniciar_planif_corto_plazo();
void* hilo_fn_corto_plazo(void* arg);

void mover_a_exec(t_proceso* proceso);
void manejar_fin_quantum(t_proceso* proceso); //para RR
t_proceso* sacar_de_ready();

// Busca una CPU libre en lista_cpus (devuelve NULL si no hay)
t_cpu* obtener_cpu_libre();

#endif
