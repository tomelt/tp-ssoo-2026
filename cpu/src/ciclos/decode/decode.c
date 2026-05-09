#include "decode.h"
 
t_instruccion* decode(char* linea) {
    t_instruccion* inst = malloc(sizeof(t_instruccion));
    inst->instruccion = NULL;
    inst->param1 = NULL;
    inst->param2 = NULL;

    char* copia = malloc(strlen(linea) + 1);
    strcpy(copia, linea);

    char* token = strtok(copia, " ");

    if (token != NULL) {
        inst->instruccion = malloc(strlen(token) + 1);
        strcpy(inst->instruccion, token);
        token = strtok(NULL, " ");
    }
    if (token != NULL) {
        inst->param1 = malloc(strlen(token) + 1);
        strcpy(inst->param1, token);
        token = strtok(NULL, " ");
    }
    if (token != NULL) {
        inst->param2 = malloc(strlen(token) + 1);
        strcpy(inst->param2, token);
    }

    free(copia);
    return inst;
}
 
void liberar_instruccion(t_instruccion* inst) {
    if (inst->instruccion) free(inst->instruccion);
    if (inst->param1) free(inst->param1);
    if (inst->param2) free(inst->param2);
    free(inst);
}
