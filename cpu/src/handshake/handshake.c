#include "handshake.h"

void mandarHandshakeCPU(int socket, uint32_t id){
    t_paquete* paquete = crear_paquete(CPU_HANDSHAKE);
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, id);
    enviar_paquete(paquete, socket);
}