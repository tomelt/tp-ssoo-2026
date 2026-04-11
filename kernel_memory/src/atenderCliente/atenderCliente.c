#include "atenderCliente.h" 

argsCliente* paqueteHilo(t_log* loggerMemory, int socket_cliente){
    argsCliente* args = malloc(sizeof(argsCliente));
    args->socket_cliente = socket_cliente;
    args->logger = loggerMemory;
    return args;
}

void* atenderCliente(void* args){
    
}


void atenderClienteMemoria(int socket_cliente, t_log* loggerMemoria){
    //Recibo el paquete para handshake
    t_paquete* paquete = recibir_paquete(socket_cliente);

    switch (paquete->opcode)
    {
    case CPU_HANDSHAKE:
        responderCpu(paquete, socket_cliente, loggerMemoria);
        confirmarHandshake(socket_cliente);
        break;

    case MS_HANDSHAKE:
        responderMemstick(paquete, socket_cliente, loggerMemoria);
        confirmarHandshake(socket_cliente);
        break;

    case SWAP_HANDSHAKE:
        uint32_t blockSize = buffer_leer_uint32 (paquete->buffer);
        uint32_t swapSize = buffer_leer_uint32 (paquete->buffer);
        responderSwap(loggerMemoria, blockSize, swapSize);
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

void responderSwap(t_log* logger, uint32_t block_size, uint32_t swap_size){
    log_info(logger, "## Modulo SWAP conectado - Bloque %u | Total %u", block_size, swap_size);
}

void responderKernelSCH(t_log* logger, int socketCliente){
    log_info(logger, "## Kernel Scheduler Conectado - FD del socket: %d", socketCliente);
}

void confirmarHandshake(int socketCliente){
    int32_t ok = 1;
    send(socketCliente, &ok, sizeof(int32_t), 0);
}



