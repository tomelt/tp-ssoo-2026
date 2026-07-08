#ifndef CPU_KERNEL_H_
#define CPU_KERNEL_H_

#include "../planificacion/planificacion.h"
#include <utils/paquetes/paquetes.h>

void enviar_dispatch_a_cpu(t_cpu* cpu, t_proceso* proceso);
void enviar_interrupcion_fin_quantum(t_cpu* cpu, uint32_t pid, uint32_t quantum_id); // SOLO AVISA, NO DESALOJA
void enviar_interrupcion_por_prioridad(t_cpu* cpu); 

void enviar_interrupcion_compactacion(t_cpu* cpu);

#endif