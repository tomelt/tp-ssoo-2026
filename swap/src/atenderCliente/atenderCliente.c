#include "atenderCliente.h"

void atenderKernelMemory(int socket_cliente, t_log* logger) {
    while (1) {
        t_paquete* paquete = recibir_paquete(socket_cliente);

        if (paquete == NULL) {
            log_error(logger, "Se perdió la conexión con Kernel Memory");
            close(socket_cliente);
            return;
        }

        switch (paquete->opcode) {
            case ESCRIBIR_STICK: {
                handle_escribir_stick(socket_cliente, paquete->buffer, logger);
                break;
            }

            case LEER_STICK: {
                handle_leer_stick(socket_cliente, paquete->buffer, logger);
                break;
            }

            default: {
                log_warning(logger, "Opcode desconocido: %d", paquete->opcode);
                break;
            }
        }

        eliminar_paquete(paquete);
    }
}