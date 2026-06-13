#ifndef DECODE_H_
#define DECODE_H_
#include <stdlib.h>

typedef enum {
    OP_NOOP, OP_SET, OP_SUM, OP_SUB, OP_JNZ,
    OP_MOV_IN, OP_MOV_OUT, OP_COPY_MEM,
    OP_MUTEX_CREATE, OP_MUTEX_LOCK, OP_MUTEX_UNLOCK,
    OP_MEM_ALLOC, OP_MEM_FREE,
    OP_SLEEP, OP_STDOUT, OP_STDIN,
    OP_INIT_PROC, OP_EXIT,
    OP_DESCONOCIDA
} t_tipo_instruccion;

typedef struct {
    t_tipo_instruccion tipo;
    char* nombre;
    char* arg1;
    char* arg2;
    char* arg3;
} t_instruccion;

t_instruccion* decodificar(char* linea);
void destruir_instruccion(t_instruccion* instr);
#endif