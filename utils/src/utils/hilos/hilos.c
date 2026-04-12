#include "hilos.h"

argsCliente* paqueteHilo(t_log* loggerMemory, int socket_cliente){
    argsCliente* args = malloc(sizeof(argsCliente));
    args->socketCliente = socket_cliente;
    args->logger = loggerMemory;
    return args;
}

void confirmarHandshake(int socket){
    uint32_t ok = 1;
    send(socket, &ok, sizeof(uint32_t), 0);
}
