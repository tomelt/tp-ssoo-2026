#ifndef EXECUTE_H_
#define EXECUTE_H_
 
#include <commons/log.h>
#include <registros/registros.h>
#include <ciclos/decode/decode.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
 
typedef enum {
    SEGUIR_EJECUTANDO,
    SYSCALL_DETECTADA
} t_resultado_execute;
 
t_resultado_execute execute(t_instruccion* inst, t_registros* registros, t_log* logger, uint32_t pid, bool* pc_modificado);
 
#endif
