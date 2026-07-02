#ifndef EXECUTE_H_
#define EXECUTE_H_
#include "../decode/decode.h"
#include "../contexto/contexto.h"
#include <mmu/mmu.h>
#include <commons/log.h>

typedef enum {
    SIGUIENTE_NORMAL,
    SIGUIENTE_SALTO,
    ES_SYSCALL,
    SEG_FAULT
} t_resultado_execute;

t_resultado_execute ejecutar_instruccion(t_instruccion* instr, t_registros* registros,
                                          t_tabla_segmentos* tabla_segmentos, uint32_t tam_max_segmento,
                                          uint32_t pid, int socket_memoria, int socket_dispatch, t_log* logger);
#endif