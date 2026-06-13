#include "./syscall.h"

void enviar_syscall(t_instruccion* instr, uint32_t pid, int socket_dispatch, t_log* logger)
{
    log_info(logger, "## (%u) - Solicitó syscall: %s", pid, instr->nombre);

    switch (instr->tipo) {
        case OP_EXIT: {
            t_paquete* paquete = crear_paquete(FIN_PROCESO);
            adherir_buffer(paquete, 0);
            enviar_paquete(paquete, socket_dispatch);
            break;
        }
        default:
            log_warning(logger, "Syscall %s no implementada todavia", instr->nombre);
            break;
    }
}