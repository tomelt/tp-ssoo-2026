#include "manejo_memory_sticks.h"

void memoria_libre(int socket) {
    t_paquete* resp = crear_paquete(ESPACIO_LIBRE);

    buffer_agregar_uint32(resp->buffer, obtener_memoria_libre());

    enviar_paquete(resp, socket);
    eliminar_paquete(resp);
}