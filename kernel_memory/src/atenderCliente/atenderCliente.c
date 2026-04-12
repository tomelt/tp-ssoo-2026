#include "atenderCliente.h" 

void* hilo_atender_cliente(void* arg) {
    argsCliente* args = (argsCliente*)arg;
    int socket = args->socketCliente;
    t_log* logger = args->logger;
    free(args);

    // Primero el handshake
    atenderClienteMemoria(socket, logger);

    // Despues seguir escuchando mensajes
    while(1) {
        t_paquete* paquete = recibir_paquete(socket);
        if (paquete == NULL) {
            log_warning(logger, "Cliente desconectado");
            close(socket);
            return NULL;
        }
        eliminar_paquete(paquete);
    }

    return NULL;
}


void atenderClienteMemoria(int socket_cliente, t_log* loggerMemoria){
    //Recibo el paquete para handshake
    t_paquete* paquete = recibir_paquete(socket_cliente);
    if (paquete == NULL) {
        log_warning(loggerMemoria, "Cliente desconectado durante handshake");
        return;
    }

    switch (paquete->opcode){
    case CPU_HANDSHAKE:
        responderCpu(paquete, socket_cliente, loggerMemoria);
        confirmarHandshake(socket_cliente);
        break;

    case MS_HANDSHAKE:
        responderMemstick(paquete, socket_cliente, loggerMemoria);
        confirmarHandshake(socket_cliente);
        break;

    case SWAP_HANDSHAKE: 
        responderSwap(paquete, loggerMemoria);
        confirmarHandshake(socket_cliente);
        break;

    case KS_HANDSHAKE:
        responderKernelSCH(loggerMemoria, socket_cliente);
        confirmarHandshake(socket_cliente);
        break;

    default:
        log_warning(loggerMemoria, "Opcode desconocido: %d", paquete->opcode);
        break;
    }

    eliminar_paquete(paquete);

}

void responderCpu(t_paquete* paquete, int socket_cliente, t_log* logger){
    uint32_t idCpu = buffer_leer_uint32(paquete->buffer);
    log_info(logger, "## CPU %u Conectada", idCpu);
}

void responderMemstick(t_paquete* paquete, int socket_cliente, t_log* logger){
    uint32_t tamanio = buffer_leer_uint32(paquete->buffer);
    log_info(logger, "## Memory Stick de %u bytes Conectada", tamanio);
}

void responderSwap(t_paquete* paquete, t_log* logger){
    uint32_t blockSize = buffer_leer_uint32(paquete->buffer);
    uint32_t swapSize = buffer_leer_uint32(paquete->buffer);
    log_info(logger, "## Modulo SWAP conectado - Bloque %u | Total %u", blockSize, swapSize);
}

void responderKernelSCH(t_log* logger, int socketCliente){
    log_info(logger, "## Kernel Scheduler Conectado - FD del socket: %d", socketCliente);
}



