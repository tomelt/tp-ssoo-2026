#include "handshake.h"

void mandarHandshakeIO(int socket, t_log* logger, char* identificador, uint32_t longitud){
    t_paquete* paquete = crear_paquete(IO_HANDSHAKE);
    adherir_buffer(paquete, sizeof(uint32_t) * 2);
    adherir_buffer(paquete, sizeof(uint32_t) + longitud);
    buffer_agregar_string(paquete->buffer, longitud, identificador);
    enviar_paquete(paquete, socket);
    resultadoHandshake(socket, "KERNEL SCHEDULER", logger);
}