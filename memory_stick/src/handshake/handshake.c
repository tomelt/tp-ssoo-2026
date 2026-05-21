#include "handshake.h"

void mandarHandshakeMS(int socket, t_log* logger, uint32_t tamanio){
    t_paquete* paquete = crear_paquete(MS_HANDSHAKE);
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, tamanio);
    enviar_paquete(paquete, socket);
    resultadoHandshake(socket, "KERNEL MEMORY", logger);
}