#include "handshake.h"

void mandarHandshakeSWAP(int socket, t_log* logger, uint32_t blockSize, uint32_t swapSize){
    t_paquete* paquete = crear_paquete(SWAP_HANDSHAKE);
    adherir_buffer(paquete, sizeof(uint32_t) * 2);
    buffer_agregar_uint32(paquete->buffer, blockSize);
    buffer_agregar_uint32(paquete->buffer, swapSize);
    enviar_paquete(paquete, socket);
    resultadoHandshake(socket, "KERNEL MEMORY", logger);
}