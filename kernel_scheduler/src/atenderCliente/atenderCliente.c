#include "atenderCliente.h"

void* hilo_atender_cliente(void* arg) {
    //Quiero abstraerlo pero no se si los paso por referencia puedo lograr que se guarden los valores que quiero
    argsCliente* args = (argsCliente*)arg;
    int socket = args->socketCliente;
    t_log* logger = args->logger;
    free(args);

    atenderClienteScheduler(socket, logger);

    while(1) {
        t_paquete* paquete = recibir_paquete(socket);
        if (paquete == NULL) {
            log_warning(logger, "Cliente desconectado");
            close(socket);
            return NULL;
        }
        // TODO tengo que procesar syscalls interrupciones
        eliminar_paquete(paquete);
    }
    return NULL;
}

void atenderClienteScheduler(int socket, t_log* logger){
    t_paquete* paquete = recibir_paquete(socket);
    if(paquete == NULL){
        log_warning(logger, "Cliente desconectado durante handshake");
        return;
    }

    switch (paquete->opcode)
    {
    case CPU_HANDSHAKE:
        responderCpu(paquete, logger);
        confirmarHandshake(socket);
        break;
    case IO_HANDSHAKE:
        responderIo(paquete, logger);
        confirmarHandshake(socket);
        break;
    default:
        log_warning(logger, "Opcode desconocido: %d", paquete->opcode);
        break;
    }

    eliminar_paquete(paquete);
}

void responderCpu(t_paquete* paquete, t_log* logger){
    uint32_t idCpu = buffer_leer_uint32(paquete->buffer);
    log_info(logger, "## CPU %u Conectada", idCpu);
}

void responderIo(t_paquete* paquete, t_log* logger){
    uint32_t tamanio = buffer_leer_uint32(paquete->buffer);
    char* nombre = buffer_leer_string(paquete->buffer, tamanio);
    log_info(logger, "## IO %s Conectada", nombre);
    free(nombre);
}




