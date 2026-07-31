#include "atenderCpu.h"

extern pthread_mutex_t mutex_memoria_fisica;
extern int socket_km_registro;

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
            if (socket == socket_km_registro) {
                log_error(logger, "Kernel Memory se desconectó. Finalizando Memory Stick.");
                exit(EXIT_FAILURE);
            }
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
                    pthread_mutex_lock(&mutex_memoria_fisica);  
                    memcpy((char*)memoria + direccion, datos, tam);
                    pthread_mutex_unlock(&mutex_memoria_fisica);
                } else {
                    log_error(logger, "Escritura fuera de limites: dir %u + tam %u > memoria %u",
                              direccion, tam, tamanio_memoria);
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
                    pthread_mutex_lock(&mutex_memoria_fisica);
                    agregar_a_buffer(resp->buffer, (char*)memoria + direccion, tam);
                    pthread_mutex_unlock(&mutex_memoria_fisica);
                } else {
                    memset(resp->buffer->stream, 0, tam);
                    log_error(logger, "Lectura fuera de limites: dir %u + tam %u > memoria %u",
                              direccion, tam, tamanio_memoria);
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