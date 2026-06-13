#include "atenderCliente.h"
#include <stdlib.h>
#include <unistd.h>
#include "../handlersMemoria/handlersMemoria.h"


void* hilo_atender_cliente(void* arg) {
    argsCliente* args = (argsCliente*)arg;
    int socket = args->socketCliente;
    t_log* logger = args->logger;
    free(args);

    atenderClienteMemoria(socket, logger);

    return NULL;
}

void atenderClienteMemoria(int socket_cliente, t_log* logger) {
    while (1) {
        t_paquete* paquete = recibir_paquete(socket_cliente);
        if(paquete == NULL) {
            log_warning(logger, "No hay paquete");
            close(socket_cliente);
            return;
        }
        switch(paquete->opcode) {
            case CPU_HANDSHAKE: {
                uint32_t idCpu = buffer_leer_uint32(paquete->buffer);
                log_info(logger, "## CPU %d conectada", idCpu);
                confirmarHandshake(socket_cliente);
                break;
            }
            case KS_HANDSHAKE: {
                log_info(logger, "## Kernel Scheduler Conectado - FD del socket: %d",socket_cliente);
                confirmarHandshake(socket_cliente);
                break;
            }
            case MS_HANDSHAKE: {
                uint32_t tamanio = buffer_leer_uint32(paquete->buffer);
                log_info(logger, "## Memory Stick de %d bytes conectada", tamanio);
                confirmarHandshake(socket_cliente);
                break;
            }
            case CREAR_PROCESO: {
                handle_crear_proceso(paquete->buffer, socket_cliente, logger);
                log_info(logger, "## Proceso creado");
                break;
            }
            case PEDIR_INSTRUCCION: {
                handle_pedir_instruccion(socket_cliente, paquete->buffer, logger);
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
                handle_lectura_mock(socket_cliente, paquete->buffer);
                break;
            }
            case ESCRIBIR_MEMORIA: {
                handle_escritura_mock(socket_cliente);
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