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
#include <string.h>
#include <cargarConfig/cargarConfig.h>

bool suspender_proceso(uint32_t, t_log*);
bool des_suspender_proceso(uint32_t, t_log*); 
void liberar_swap_de_proceso(uint32_t, t_log*);
bool escribir_en_swap_suspendido(uint32_t pid, uint32_t direccion_logica, uint32_t tamanio, void* datos, t_log* logger);
bool leer_de_swap_suspendido(uint32_t pid, uint32_t direccion_logica, uint32_t tamanio, void* destino, t_log* logger);

#endif