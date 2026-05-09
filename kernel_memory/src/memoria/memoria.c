#include "memoria.h"

void manejo_memoria_libre(int socket) {
    t_paquete* resp = crear_paquete(PEDIR_ESPACIO_LIBRE);

    // buffer_agregar_uint32(resp->buffer, obtener_memoria_libre());

    enviar_paquete(resp, socket);
    eliminar_paquete(resp);
}

void manejo_leer_memoria(int socket) {
    t_paquete* resp = crear_paquete(LEER_MEMORIA);

    buffer_agregar_string(resp->buffer, 3, "OK");

    enviar_paquete(resp, socket);
    eliminar_paquete(resp);
}

void manejo_escribir_memoria(int socket) {
    t_paquete* resp = crear_paquete(ESCRIBIR_MEMORIA);

    buffer_agregar_string(resp->buffer, 3, "OK");

    enviar_paquete(resp, socket);
    eliminar_paquete(resp);
}