#ifndef GESTION_SWAP_H
#define GESTION_SWAP_H

#include <administracion/administracion.h>
#include <segmentacion/segmentacion.h>
#include <contexto/contexto.h>
#include <commons/string.h>
#include <commons/log.h>
#include <utils/paquetes/paquetes.h>
#include <math.h>
#include <stdint.h>
#include <stdbool.h>

bool suspender_proceso(uint32_t, t_log*);
bool des_suspender_proceso(uint32_t, t_log*); 
void liberar_swap_de_proceso(uint32_t, t_log*);

#endif