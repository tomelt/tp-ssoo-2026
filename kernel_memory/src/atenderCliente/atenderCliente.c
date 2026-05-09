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

        actuar_segun_opcode(socket, paquete, logger);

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
        uint32_t idCpu = buffer_leer_uint32(paquete->buffer);
        log_info(loggerMemoria, "## CPU %u Conectada", idCpu);
        confirmarHandshake(socket_cliente);
        break;

    case MS_HANDSHAKE:
        uint32_t tamanio = buffer_leer_uint32(paquete->buffer);
        log_info(loggerMemoria, "## Memory Stick de %u bytes Conectada", tamanio);
        confirmarHandshake(socket_cliente);
        //agregar_a_lista_de_ms(socket_cliente, tamanio);
        break;

    case SWAP_HANDSHAKE: 
        uint32_t blockSize = buffer_leer_uint32(paquete->buffer);
        uint32_t swapSize = buffer_leer_uint32(paquete->buffer);
        log_info(loggerMemoria, "## Modulo SWAP conectado - Bloque %u | Total %u", blockSize, swapSize);
        confirmarHandshake(socket_cliente);
        break;

    case KS_HANDSHAKE:
        log_info(loggerMemoria, "## Kernel Scheduler Conectado - FD del socket: %d", socket_cliente);
        confirmarHandshake(socket_cliente);
        break;

    default:
        log_warning(loggerMemoria, "Opcode desconocido: %d", paquete->opcode);
        break;
    }

    eliminar_paquete(paquete);

}

void actuar_segun_opcode(int socket, t_paquete* paquete, t_log* logger){
    switch(paquete->opcode){
         case CREAR_PROCESO:
            int pid = buffer_leer_uint32(paquete->buffer);
            uint32_t longitud_path = buffer_leer_uint32(paquete->buffer);
            char* path = buffer_leer_string(paquete->buffer, longitud_path);
            crear_contexto(pid);          
            //crear_proceso(pid, path);     
           break;

       case PEDIR_INSTRUCCION:
           //manejo_pedir_instruccion(socket, paquete->buffer);
           break;

       case PEDIR_ESPACIO_LIBRE:
           manejo_memoria_libre(socket);
           break;

       case LEER_MEMORIA:
           manejo_leer_memoria(socket);
           break;

       case ESCRIBIR_MEMORIA:
           manejo_escribir_memoria(socket);
           break;

       default:
           log_warning(logger, "Opcode desconocido");
           break;
   }
}

