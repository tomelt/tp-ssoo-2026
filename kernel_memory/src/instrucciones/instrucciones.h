#ifndef INSTRUCCIONES_H
#define INSTRUCCIONES_H

#include <commons/collections/list.h>
#include <commons/collections/dictionary.h>
#include <commons/string.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "../../utils/src/utils/paquetes/paquetes.h"

t_list* cargar_instrucciones(char*);
char* obtener_instruccion(int, int);
void guardar_instrucciones(int, t_list*);
void manejar_crear_proceso(t_buffer*);
void manejar_pedir_instruccion(int, t_buffer*);

#endif