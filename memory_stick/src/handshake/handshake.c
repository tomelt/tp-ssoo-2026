#include "handshake.h"

#include "handshake.h"

void mandarHandshakeMS(int socket, uint32_t tamanio)
{
    t_paquete* paquete = crear_paquete(MS_HANDSHAKE);
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, tamanio);
    enviar_paquete(paquete, socket);
}

void enviar_info_stick(int socket, char* ip, char* puerto)
{
    t_paquete* paquete = crear_paquete(INFO_STICK);
    uint32_t longitud_ip = strlen(ip) + 1;
    uint32_t longitud_puerto = strlen(puerto) + 1;
    adherir_buffer(paquete, sizeof(uint32_t) + longitud_ip
                          + sizeof(uint32_t) + longitud_puerto);
    buffer_agregar_string(paquete->buffer, ip);
    buffer_agregar_string(paquete->buffer, puerto);
    enviar_paquete(paquete, socket);
}