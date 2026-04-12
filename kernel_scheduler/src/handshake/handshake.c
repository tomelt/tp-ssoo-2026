#include "handshake.h"

void mandarHandshakeSCH(int socket){
    t_paquete* paquete = crear_paquete(KS_HANDSHAKE);
    adherir_buffer(paquete, 0);
    enviar_paquete(paquete, socket);
}