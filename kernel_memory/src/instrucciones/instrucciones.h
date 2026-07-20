#ifndef INSTRUCCIONES_H
#define INSTRUCCIONES_H

#include <commons/collections/list.h>
#include <commons/collections/dictionary.h>
#include <commons/string.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <../../utils/src/utils/paquetes/paquetes.h>
#include <contexto/contexto.h>
#include <pthread.h>
#include <stdbool.h>

void iniciar_instrucciones();
t_list* cargar_instrucciones(char*);
bool crear_proceso(int, char*);
char* obtener_instruccion(int, int);
void eliminar_instrucciones(uint32_t);

#endif