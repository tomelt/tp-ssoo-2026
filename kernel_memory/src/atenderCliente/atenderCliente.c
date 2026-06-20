#include "atenderCliente.h"


void* hilo_atender_cliente(void* arg) {
    argsCliente* args = (argsCliente*)arg;
    int socket = args->socketCliente;
    t_log* logger = args->logger;
    free(args);

    atenderClienteMemoria(socket, logger);

    return NULL;
}

void atenderClienteMemoria(int socket_cliente, t_log* logger){
    while (1) {
        t_paquete* paquete = recibir_paquete(socket_cliente);
        if(paquete == NULL) {
            if(es_socket_memory_stick(socket_cliente)) {
                log_error(logger, "Memory Stick desconectado - Memoria corrupta");
                notificar_memoria_corrupta();
            }

            log_warning(logger, "Cliente desconectado");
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
                set_socket_kernel_scheduler(socket_cliente);
                break;
            }
            case MS_HANDSHAKE: {
                uint32_t tamanio = buffer_leer_uint32(paquete->buffer);
                log_info(logger, "## Memory Stick de %d bytes Conectada", tamanio);
                registrar_memory_stick(socket_cliente, tamanio);
                notificar_nueva_memoria();
                confirmarHandshake(socket_cliente);
                break;
            }
            case CREAR_PROCESO: {
                handle_crear_proceso(paquete->buffer, socket_cliente, logger);
                log_info(logger, "## Proceso creado");
                break;
            }
            case FINALIZAR_PROCESO: {
                handle_finalizar_proceso(paquete->buffer, socket_cliente);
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
                handle_leer_memoria(socket_cliente, paquete->buffer, logger);
                break;
            }
            case ESCRIBIR_MEMORIA: {
                handle_escribir_memoria(socket_cliente, paquete->buffer, logger);
                break;
            }
            case CREAR_SEGMENTO: {
                handle_crear_segmento(paquete->buffer, socket_cliente, logger);
                break;
            }
            case ELIMINAR_SEGMENTO: {
                handle_eliminar_segmento(paquete->buffer, socket_cliente);
                break;
            }
            case CPUS_DESALOJADAS: {
                handle_cpus_desalojadas(logger);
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