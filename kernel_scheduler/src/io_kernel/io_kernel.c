#include "io_kernel.h"
 
void enviar_sleep_a_io(t_io* io, uint32_t pid, uint32_t tiempo_ms) {
    t_paquete* paquete = crear_paquete(SLEEP_IO);

    adherir_buffer(paquete,
                   sizeof(uint32_t)   // PID
                 + sizeof(uint32_t)); // tiempo

    buffer_agregar_uint32(paquete->buffer, pid);
    buffer_agregar_uint32(paquete->buffer, tiempo_ms);

    enviar_paquete(paquete, io->fd);
}
