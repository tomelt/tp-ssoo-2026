#include "atenderCliente.h"

void* atenderClienteMemoria(void* arg) {
    
    argsCliente* args = (argsCliente*) arg;
    int socket_cliente = args->socketCliente;
    t_log* logger = args->logger;
    free(args);
    
    while (1) {
        t_paquete* paquete = recibir_paquete(socket_cliente);

        if(paquete == NULL) {
            log_warning(logger, "Cliente desconectado");
            close(socket_cliente);
            return EXIT_FAILURE;
        }

        switch(paquete->opcode) {
            case CPU_HANDSHAKE: {
                
                uint32_t idCpu = buffer_leer_uint32(paquete->buffer);
                log_info(logger, "## CPU %d conectada", idCpu);
                int32_t confirmacion = 1;
                send(socket_cliente, &confirmacion, sizeof(int32_t), 0);
                break;
            }

            case KS_HANDSHAKE: {
                log_info(logger, "## Kernel Scheduler conectado");
                int32_t confirmacion = 1;
                send(socket_cliente, &confirmacion, sizeof(int32_t), 0);
                break;
            }

            case MS_HANDSHAKE: {
                uint32_t tamanio = buffer_leer_uint32(paquete->buffer);
                log_info(logger, "## Memory Stick de %d bytes conectada", tamanio);
                break;
            }

            case CREAR_PROCESO: {
                handle_crear_proceso(paquete->buffer, socket_cliente);
                log_info(logger, "## Proceso creado");
                break;
            }

            case PEDIR_INSTRUCCION: {
                handle_pedir_instruccion(socket_cliente, paquete->buffer);
                break;
            }

            case PEDIR_CONTEXTO: {
                handle_pedir_contexto(socket_cliente, paquete->buffer, logger);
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
                handle_lectura(socket_cliente, paquete->buffer);
                break;
            }

            case ESCRIBIR_MEMORIA: {
                handle_escritura(socket_cliente, paquete->buffer);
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