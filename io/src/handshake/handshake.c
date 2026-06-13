#include "handshake.h"

void mandarHandshakeIO(int socket, char* tipo){
    uint32_t longitud = strlen(tipo) + 1;
    t_paquete* paquete = crear_paquete(IO_HANDSHAKE);
    adherir_buffer(paquete, sizeof(uint32_t) + longitud);
    buffer_agregar_uint32(paquete->buffer, longitud);
    agregar_a_buffer(paquete->buffer, tipo, longitud);
    enviar_paquete(paquete, socket);
}