#ifndef IO_KERNEL_H_
#define IO_KERNEL_H_

#include "../planificacion/planificacion.h"
#include "../planif_largo_plazo/planif_largo_plazo.h"
#include "../planif_corto_plazo/planif_corto_plazo.h"

//fd = socket
t_io* buscar_io_por_tipo(char* tipo_io);
void bloquear_proceso_por_io(t_proceso* proceso, t_cpu* cpu, char* tipo_io);
void finalizar_io(char* tipo_io);
void enviar_sleep_a_io(t_io* io, uint32_t pid, uint32_t tiempo_ms);

#endif