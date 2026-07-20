#ifndef HANDLERS_MEMORIA_H
#define HANDLERS_MEMORIA_H

#include <commons/log.h>
#include <contexto/contexto.h>
#include <instrucciones/instrucciones.h>
#include <utils/paquetes/paquetes.h>
#include <segmentacion/segmentacion.h>
#include <gestionSwap/gestionSwap.h>
#include <ioFisica/ioFisica.h>
#include <cargarConfig/cargarConfig.h>
#include <contexto/contexto.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>

void handle_crear_proceso(t_buffer*, int, t_log*);
void handle_pedir_instruccion(int, t_buffer*, t_log*);
void handle_pedir_contexto(int, t_buffer*, t_log*);
void handle_actualizar_contexto(t_buffer*);
void handle_memoria_libre(int);
void handle_lectura_memoria(int, t_buffer*, t_log*);
void handle_escritura_memoria(int, t_buffer*, t_log*);
void handle_lectura_memoria_logica(int, t_buffer*, t_log*);
void handle_escritura_memoria_logica(int, t_buffer*, t_log*);
void handle_crear_segmento(int, t_buffer*, t_log*);
void handle_eliminar_segmento(int, t_buffer*, t_log*);
void handle_suspender_proceso(int, t_buffer*, t_log*);
void handle_des_suspender_proceso(int, t_buffer*, t_log*);
void handle_finalizar_proceso(int, t_buffer*, t_log*);

#endif