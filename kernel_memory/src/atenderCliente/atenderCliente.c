#include "atenderCliente.h"
#include <ioFisica/ioFisica.h>
#include <administracion/administracion.h>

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

        if (paquete == NULL) {
            if (socket_pertenece_a_memory_stick(socket_cliente)) {
                log_error(logger,
                        "Se desconectó un Memory Stick. Se notifica MEMORIA_CORRUPTA al Kernel Scheduler.");

                disparar_bsod(logger);
            } else {
                log_warning(logger, "Cliente desconectado");
            }

            close(socket_cliente);
            return;
        }
        
        switch(paquete->opcode) {
            case CPU_HANDSHAKE: {
                uint32_t idCpu = buffer_leer_uint32(paquete->buffer);
                log_info(logger, "## CPU %d conectada", idCpu);
                confirmarHandshake(socket_cliente);
                registrar_cpu(socket_cliente);                    // NUEVO
                enviar_sticks_existentes_a_cpu(socket_cliente);   // NUEVO
                break;
            }
            case KS_HANDSHAKE: {
                socket_scheduler = socket_cliente;
                log_info(logger, "## Kernel Scheduler Conectado - FD del socket: %d",socket_cliente);
                confirmarHandshake(socket_cliente);
                break;
            }
            case MS_HANDSHAKE: {
                uint32_t tamanio = buffer_leer_uint32(paquete->buffer);
                registrar_memory_stick(socket_cliente, tamanio);
                log_info(logger, "## Memory Stick de %d bytes Conectada", tamanio);
                confirmarHandshake(socket_cliente);
                
                if (socket_scheduler != -1) {
                    t_paquete* aviso = crear_paquete(NUEVA_MEMORIA_DISPONIBLE);
                    adherir_buffer(aviso, 0);
                    enviar_paquete(aviso, socket_scheduler);
                }
                break;
            }
            case SWAP_HANDSHAKE: {
                uint32_t block_size = buffer_leer_uint32(paquete->buffer);
                uint32_t swap_size = buffer_leer_uint32(paquete->buffer);
                socket_swap = socket_cliente;
                tamanio_bloque_swap = block_size;
                inicializar_bitmap_swap(block_size, swap_size);
                log_info(logger, "## SWAP Conectado. Tamaño: %d, Bloques de: %d", swap_size, block_size);
                confirmarHandshake(socket_cliente);
                eliminar_paquete(paquete);
                return;
            }
            case CREAR_PROCESO: {
                handle_crear_proceso(paquete->buffer, socket_cliente, logger);
                break;
            }
            case FINALIZAR_PROCESO: {
                handle_finalizar_proceso(socket_cliente, paquete->buffer, logger);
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
                handle_lectura_memoria(socket_cliente, paquete->buffer, logger);
                break;
            }
            case ESCRIBIR_MEMORIA: {
                handle_escritura_memoria(socket_cliente, paquete->buffer, logger);
                break;
            }
            case LEER_MEMORIA_LOGICA: {
                handle_lectura_memoria_logica(socket_cliente, paquete->buffer, logger);
                break;
            }

            case ESCRIBIR_MEMORIA_LOGICA: {
                handle_escritura_memoria_logica(socket_cliente, paquete->buffer, logger);
                break;
            }
            case CREAR_SEGMENTO: {
                handle_crear_segmento(socket_cliente, paquete->buffer, logger);
                break;
            }
            case ELIMINAR_SEGMENTO: {
                handle_eliminar_segmento(socket_cliente, paquete->buffer, logger);
                break;
            }
            case SUSPENDER_PROCESO: {
                handle_suspender_proceso(socket_cliente, paquete->buffer, logger);
                break;
            }
            case DES_SUSPENDER_PROCESO: {
                handle_des_suspender_proceso(socket_cliente, paquete->buffer, logger);
                break;
            }
            case CPUS_DESALOJADAS: {
                ejecutar_compactacion(logger);
                t_paquete* resp = crear_paquete(COMPACTACION_FINALIZADA);
                adherir_buffer(resp, 0);
                enviar_paquete(resp, socket_cliente); 
                break;
            }
            case INFO_STICK: {
                uint32_t longitud_ip = buffer_leer_uint32(paquete->buffer);
                char* ip = buffer_leer_string(paquete->buffer, longitud_ip);
                uint32_t longitud_puerto = buffer_leer_uint32(paquete->buffer);
                char* puerto = buffer_leer_string(paquete->buffer, longitud_puerto);

                guardar_info_stick(socket_cliente, ip, puerto);
                log_info(logger, "## Memory Stick registrado en %s:%s", ip, puerto);

                t_mem_stick* stick = buscar_stick_por_socket(socket_cliente);
                if (stick != NULL) {
                    avisar_stick_a_cpus(stick);
                }

                free(ip);
                free(puerto);
                eliminar_paquete(paquete);
                return;
            }
            default: {
                log_warning(logger, "Opcode desconocido: %d", paquete->opcode);
                break;
            }
        }
        eliminar_paquete(paquete);
    }
}