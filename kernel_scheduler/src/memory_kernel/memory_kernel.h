#ifndef MEMORY_KERNEL_H_
#define MEMORY_KERNEL_H_

#include "../planificacion/planificacion.h"
#include "../planif_largo_plazo/planif_largo_plazo.h"
#include "../planif_corto_plazo/planif_corto_plazo.h"
#include <utils/paquetes/paquetes.h>
#include <string.h>

void enviar_crear_proceso_a_memory(int socket_memoria, t_proceso* proceso);
#endif
