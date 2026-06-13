#ifndef SYSCALLS_H_
#define SYSCALLS_H_
#include "../decode/decode.h"
#include "../contexto/contexto.h"
#include <utils/paquetes/paquetes.h>
#include <commons/log.h>

void enviar_syscall(t_instruccion* instr, t_registros* registros, uint32_t pid, int socket_dispatch, t_log* logger);
#endif