#ifndef EXECUTE_H_
#define EXECUTE_H_
#include "../decode/decode.h"
#include "../contexto/contexto.h"
#include <commons/log.h>

typedef enum {
    SIGUIENTE_NORMAL,
    SIGUIENTE_SALTO,
    ES_SYSCALL
} t_resultado_execute;

t_resultado_execute ejecutar_instruccion(t_instruccion* instr, t_registros* registros, uint32_t pid, t_log* logger);
#endif