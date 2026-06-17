#ifndef PLANIF_CORTO_PLAZO_H_
#define PLANIF_CORTO_PLAZO_H_
#include "../planificacion/planificacion.h"
#include <cpu_kernel/cpu_kernel.h>
#include "../planif_largo_plazo/planif_largo_plazo.h"


//Se encargará de gestionar las transiciones entre los estados READY y EXEC. 


typedef enum{
    FIFO,
    RR,
    CMN
}t_algoritmo_planif;

extern t_algoritmo_planif algoritmo_actual;
extern uint32_t quantum_ms; // para RR




void iniciar_planif_corto_plazo();
void* hilo_fn_corto_plazo(void* arg);

void mover_a_exec(t_proceso* proceso, t_cpu* cpu); // le asigna una cpu

t_proceso* sacar_de_ready();

// Busca una CPU libre en lista_cpus (devuelve NULL si no hay)
t_cpu* obtener_cpu_libre();

void liberar_cpu(t_cpu* cpu);

void iniciar_timer_quantum(t_cpu* cpu);

// Hilo usado como timer
void* hilo_timer_quantum(void* arg);

void desalojar_por_fin_de_quantum(t_cpu* cpu);
void enviar_interrupcion_fin_quantum(t_cpu* cpu);

#endif
