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

    case CREAR_PROCESO: {
        handle_crear_proceso(paquete->buffer);
        break;
    }

    case PEDIR_INSTRUCCION: {
        handle_pedir_instruccion(socket_cliente, paquete->buffer);
        break;
    }

    case PEDIR_CONTEXTO: {
        handle_pedir_contexto(socket_cliente, paquete->buffer);
        break;
    }

    case ACTUALIZAR_CONTEXTO: {
        handle_actualizar_contexto(paquete->buffer);
        break;
    }

    case PEDIR_ESPACIO_LIBRE: {
        handle_memoria_libre(socket_cliente);
        break;
    }

    case LEER_MEMORIA: {
    handle_lectura_mock(socket_cliente);
    break;
}

    case ESCRIBIR_MEMORIA: {
        handle_escritura_mock(socket_cliente);
        break;
    }

    default:
        log_warning(loggerMemoria, "Opcode desconocido: %d", paquete->opcode);
        break;
    }

    eliminar_paquete(paquete);

}

void actuar_segun_opcode(int socket, t_paquete* paquete, t_log* logger){
    switch(paquete->opcode){
        case CREAR_PROCESO: {
            int pid = buffer_leer_uint32(paquete->buffer);
            uint32_t longitud_path = buffer_leer_uint32(paquete->buffer);
            char* path = buffer_leer_string(paquete->buffer, longitud_path);
            crear_contexto(pid);          
            crear_proceso(pid, path); 
            free(path);    
            break;
        }    
        case PEDIR_INSTRUCCION: {
            //manejo_pedir_instruccion(socket, paquete->buffer);
            break;
        }
        case PEDIR_ESPACIO_LIBRE: {
            manejo_memoria_libre(socket);
            break;
        }
        case LEER_MEMORIA: {
            manejo_leer_memoria(socket);
            break;
        }
        case ESCRIBIR_MEMORIA: {
            manejo_escribir_memoria(socket);
            break;
        }
        default: {
           log_warning(logger, "Opcode desconocido");
           break;
        }
   }
}

