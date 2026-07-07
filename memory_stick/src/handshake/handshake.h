#ifndef HANDSHAKEMS_H_
#define HANDSHAKEMS_H_

#include <utils/handshake/handshake.h>
#include <utils/paquetes/paquetes.h>

void mandarHandshakeMS(int socket, uint32_t tamanio);
void enviar_info_stick(int socket, char* ip, char* puerto);

#endif