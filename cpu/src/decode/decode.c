#include "decode.h"
#include <string.h>

static t_tipo_instruccion tipo_desde_nombre(char* nombre)
{
    if (strcmp(nombre, "NOOP") == 0) return OP_NOOP;
    if (strcmp(nombre, "SET") == 0) return OP_SET;
    if (strcmp(nombre, "SUM") == 0) return OP_SUM;
    if (strcmp(nombre, "SUB") == 0) return OP_SUB;
    if (strcmp(nombre, "JNZ") == 0) return OP_JNZ;
    if (strcmp(nombre, "MOV_IN") == 0) return OP_MOV_IN;
    if (strcmp(nombre, "MOV_OUT") == 0) return OP_MOV_OUT;
    if (strcmp(nombre, "COPY_MEM") == 0) return OP_COPY_MEM;
    if (strcmp(nombre, "MUTEX_CREATE") == 0) return OP_MUTEX_CREATE;
    if (strcmp(nombre, "MUTEX_LOCK") == 0) return OP_MUTEX_LOCK;
    if (strcmp(nombre, "MUTEX_UNLOCK") == 0) return OP_MUTEX_UNLOCK;
    if (strcmp(nombre, "MEM_ALLOC") == 0) return OP_MEM_ALLOC;
    if (strcmp(nombre, "MEM_FREE") == 0) return OP_MEM_FREE;
    if (strcmp(nombre, "SLEEP") == 0) return OP_SLEEP;
    if (strcmp(nombre, "STDOUT") == 0) return OP_STDOUT;
    if (strcmp(nombre, "STDIN") == 0) return OP_STDIN;
    if (strcmp(nombre, "INIT_PROC") == 0) return OP_INIT_PROC;
    if (strcmp(nombre, "EXIT") == 0) return OP_EXIT;
    return OP_DESCONOCIDA;
}

static char* tomar_token(char** saveptr)
{
    char* token = strtok_r(NULL, " \t", saveptr);
    return token ? strdup(token) : NULL;
}

t_instruccion* decodificar(char* linea)
{
    t_instruccion* instr = malloc(sizeof(t_instruccion));

    char* copia = strdup(linea);
    char* saveptr = NULL;
    char* primero = strtok_r(copia, " \t", &saveptr);

    instr->nombre = strdup(primero ? primero : "");
    instr->tipo = tipo_desde_nombre(instr->nombre);

    instr->arg1 = tomar_token(&saveptr);
    instr->arg2 = tomar_token(&saveptr);
    instr->arg3 = tomar_token(&saveptr);

    free(copia);
    return instr;
}

void destruir_instruccion(t_instruccion* instr)
{
    free(instr->nombre);
    free(instr->arg1);
    free(instr->arg2);
    free(instr->arg3);
    free(instr);
}