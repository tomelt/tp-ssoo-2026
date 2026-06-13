#include "handshake.h"

void mandarHandshakeCPU(int socket, t_opcode tipo, uint32_t id_cpu){
    t_paquete* paquete = crear_paquete(tipo);
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, id_cpu);
    enviar_paquete(paquete, socket);
}