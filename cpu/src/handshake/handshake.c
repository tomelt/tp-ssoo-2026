#include "handshake.h"

void mandarHandshakeCPU(int socket, uint32_t id){
    t_paquete* paquete = crear_paquete(CPU_HANDSHAKE);
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, id);
    enviar_paquete(paquete, socket);
}

void mandarHandshakeInterrupt(int socket_interrupt, configValor* valoresCpu){
    t_paquete* p2 = crear_paquete(CPU_INTERRUPT_HANDSHAKE);
    adherir_buffer(p2, sizeof(uint32_t));
    buffer_agregar_uint32(p2->buffer, valoresCpu->idCpu);
    enviar_paquete(p2, socket_interrupt);
}

void mandarHandshakeDispatch(int socket_dispatch, configValor* valoresCpu){
    t_paquete* p1 = crear_paquete(CPU_DISPATCH_HANDSHAKE);
    adherir_buffer(p1, sizeof(uint32_t));
    buffer_agregar_uint32(p1->buffer, valoresCpu->idCpu);
    enviar_paquete(p1, socket_dispatch);
}