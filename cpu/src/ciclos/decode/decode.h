#ifndef DECODE_H_
#define DECODE_H_
 
#include <stdlib.h>
#include <string.h>
 
typedef struct {
    char* instruccion;
    char* param1;
    char* param2;
} t_instruccion;
 
t_instruccion* decode(char* linea);
void liberar_instruccion(t_instruccion* inst);
 
#endif
