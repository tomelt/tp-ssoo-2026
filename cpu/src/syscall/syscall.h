#ifndef SYSCALLS_H_
#define SYSCALLS_H_
#include "../decode/decode.h"
#include <utils/paquetes/paquetes.h>
#include <commons/log.h>

void enviar_syscall(t_instruccion* instr, uint32_t pid, int socket_dispatch, t_log* logger);
#endif