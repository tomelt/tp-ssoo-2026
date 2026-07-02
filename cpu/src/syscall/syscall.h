#ifndef SYSCALLS_H_
#define SYSCALLS_H_
#include "../decode/decode.h"
#include "../contexto/contexto.h"
#include <utils/paquetes/paquetes.h>
#include <commons/log.h>

typedef enum {
    SYSCALL_LIBERA_CPU,    // SLEEP, STDIN, STDOUT, EXIT, SEG_FAULT: liberan la CPU, no esperan respuesta
    SYSCALL_SINCRONICA     // MEM_ALLOC, MEM_FREE, MUTEX_CREATE/LOCK/UNLOCK: esperan respuesta, siguen el ciclo
} t_tipo_syscall;

t_tipo_syscall enviar_syscall(t_instruccion* instr, t_registros* registros, uint32_t pid, int socket_dispatch, t_log* logger);
#endif