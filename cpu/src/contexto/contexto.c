#include "contexto.h"

void pedir_contexto(int socket_memoria, uint32_t pid, t_registros* registros)
{
    t_paquete* paquete = crear_paquete(PEDIR_CONTEXTO);
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, pid);
    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = recibir_paquete(socket_memoria);
    if (respuesta == NULL) {
        perror("Se perdio la conexion con Kernel Memory al pedir contexto");
        exit(EXIT_FAILURE);
    }

    registros->pc  = buffer_leer_uint32(respuesta->buffer);
    registros->ax  = buffer_leer_uint8(respuesta->buffer);
    registros->bx  = buffer_leer_uint8(respuesta->buffer);
    registros->cx  = buffer_leer_uint8(respuesta->buffer);
    registros->dx  = buffer_leer_uint8(respuesta->buffer);
    registros->eax = buffer_leer_uint32(respuesta->buffer);
    registros->ebx = buffer_leer_uint32(respuesta->buffer);
    registros->ecx = buffer_leer_uint32(respuesta->buffer);
    registros->edx = buffer_leer_uint32(respuesta->buffer);
    registros->si  = buffer_leer_uint32(respuesta->buffer);
    registros->di  = buffer_leer_uint32(respuesta->buffer);

    eliminar_paquete(respuesta);
}

void actualizar_contexto(int socket_memoria, uint32_t pid, t_registros* registros)
{
    t_paquete* paquete = crear_paquete(ACTUALIZAR_CONTEXTO);
    adherir_buffer(paquete, sizeof(uint32_t) + 32); // PID + 32 bytes de registros
    buffer_agregar_uint32(paquete->buffer, pid);
    buffer_agregar_uint32(paquete->buffer, registros->pc);
    buffer_agregar_uint8(paquete->buffer, registros->ax);
    buffer_agregar_uint8(paquete->buffer, registros->bx);
    buffer_agregar_uint8(paquete->buffer, registros->cx);
    buffer_agregar_uint8(paquete->buffer, registros->dx);
    buffer_agregar_uint32(paquete->buffer, registros->eax);
    buffer_agregar_uint32(paquete->buffer, registros->ebx);
    buffer_agregar_uint32(paquete->buffer, registros->ecx);
    buffer_agregar_uint32(paquete->buffer, registros->edx);
    buffer_agregar_uint32(paquete->buffer, registros->si);
    buffer_agregar_uint32(paquete->buffer, registros->di);
    enviar_paquete(paquete, socket_memoria);
}