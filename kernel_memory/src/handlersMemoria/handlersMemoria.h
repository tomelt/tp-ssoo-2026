#ifndef HANDLERS_MEMORIA_H
#define HANDLERS_MEMORIA_H
#include <commons/log.h>
#include <contexto/contexto.h>
#include <instrucciones/instrucciones.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <utils/paquetes/paquetes.h>

void handle_crear_proceso(t_buffer*, int, t_log*);
void handle_pedir_instruccion(int, t_buffer*, t_log*);
void handle_pedir_contexto(int, t_buffer*, t_log*);
void handle_actualizar_contexto(t_buffer*);
void handle_memoria_libre(int);
void handle_lectura_mock(int, t_buffer*);
void handle_escritura_mock(int );

#endif