#include "./atenderCpu.h"
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

void* hilo_atender_cliente(void* arg) {
    argsCliente* args = (argsCliente*)arg;
    int socket = args->socketCliente;
    t_log* logger = args->logger;
    free(args);

    atenderCliente(socket, logger);

    return NULL;
}

void atenderCliente(int socket, t_log* logger)
{
    while (1) {
        t_paquete* paquete = recibir_paquete(socket);

        if (paquete == NULL) {
            log_warning(logger, "Cliente desconectado");
            return;
        }

        switch (paquete->opcode) {

            case CPU_HANDSHAKE: {
                uint32_t id_cpu = buffer_leer_uint32(paquete->buffer);
                log_info(logger, "## CPU %u Conectada", id_cpu);
                confirmarHandshake(socket);
                break;
            }

            case ESCRIBIR_STICK: {
                uint32_t direccion = buffer_leer_uint32(paquete->buffer);
                uint32_t tam = buffer_leer_uint32(paquete->buffer);
                char* datos = buffer_leer_string(paquete->buffer, tam);

                usleep(memory_delay * 1000);

                if (direccion + tam <= tamanio_memoria) {
                    memcpy((char*)memoria + direccion, datos, tam);
                }
                free(datos);

                log_info(logger, "## Escritura de %u bytes", tam);

                t_paquete* resp = crear_paquete(ESCRITURA_STICK_OK);
                adherir_buffer(resp, 0);
                enviar_paquete(resp, socket);
                break;
            }

            case LEER_STICK: {
                uint32_t direccion = buffer_leer_uint32(paquete->buffer);
                uint32_t tam = buffer_leer_uint32(paquete->buffer);

                usleep(memory_delay * 1000);

                t_paquete* resp = crear_paquete(LECTURA_STICK_OK);
                adherir_buffer(resp, tam);
                if (direccion + tam <= tamanio_memoria) {
                    agregar_a_buffer(resp->buffer, (char*)memoria + direccion, tam);
                } else {
                    memset(resp->buffer->stream, 0, tam);
                }
                enviar_paquete(resp, socket);

                log_info(logger, "## Lectura de %u bytes", tam);
                break;
            }

            default:
                log_warning(logger, "Opcode desconocido: %d", paquete->opcode);
                break;
        }

        eliminar_paquete(paquete);
    }
}