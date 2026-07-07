#include "handshake.h"


void mandarHandshakeCPU(int socket, uint32_t id){
    t_paquete* paquete = crear_paquete(CPU_HANDSHAKE);
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, id_cpu);
    enviar_paquete(paquete, socket);
}

void mandarHandshakeDispatch(int socket, uint32_t id){
    t_paquete* paquete = crear_paquete(CPU_DISPATCH_HANDSHAKE);
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, id);
    enviar_paquete(paquete, socket);
}

void mandarHandshakeInterrupt(int socket, uint32_t id){
    t_paquete* paquete = crear_paquete(CPU_INTERRUPT_HANDSHAKE);
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, id);
    enviar_paquete(paquete, socket);
}