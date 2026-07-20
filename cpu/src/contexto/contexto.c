#include "contexto.h"

void pedir_contexto(int socket_memoria, uint32_t pid, t_contexto_cpu* contexto, t_log* logger)
{
    t_paquete* paquete = crear_paquete(PEDIR_CONTEXTO);
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, pid);
    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = esperar_respuesta_memoria(socket_memoria, valoresCpu.idCpu, logger);
    if (respuesta == NULL) {
        perror("Se perdio la conexion con Kernel Memory al pedir contexto");
        exit(EXIT_FAILURE);
    }

    contexto->registros.pc  = buffer_leer_uint32(respuesta->buffer);
    contexto->registros.ax  = buffer_leer_uint8(respuesta->buffer);
    contexto->registros.bx  = buffer_leer_uint8(respuesta->buffer);
    contexto->registros.cx  = buffer_leer_uint8(respuesta->buffer);
    contexto->registros.dx  = buffer_leer_uint8(respuesta->buffer);
    contexto->registros.eax = buffer_leer_uint32(respuesta->buffer);
    contexto->registros.ebx = buffer_leer_uint32(respuesta->buffer);
    contexto->registros.ecx = buffer_leer_uint32(respuesta->buffer);
    contexto->registros.edx = buffer_leer_uint32(respuesta->buffer);
    contexto->registros.si  = buffer_leer_uint32(respuesta->buffer);
    contexto->registros.di  = buffer_leer_uint32(respuesta->buffer);

    uint32_t cantidad_segmentos = buffer_leer_uint32(respuesta->buffer);
    contexto->tabla_segmentos = malloc(sizeof(t_tabla_segmentos));
    contexto->tabla_segmentos->segmentos = list_create();

    for (uint32_t i = 0; i < cantidad_segmentos; i++) {
        t_segmento* seg = malloc(sizeof(t_segmento));
        seg->id     = buffer_leer_uint32(respuesta->buffer);
        seg->base   = buffer_leer_uint32(respuesta->buffer);
        seg->limite = buffer_leer_uint32(respuesta->buffer);
        list_add(contexto->tabla_segmentos->segmentos, seg);
    }

    eliminar_paquete(respuesta);
}

void actualizar_contexto(int socket_memoria, uint32_t pid, t_registros* registros)
{
    t_paquete* paquete = crear_paquete(ACTUALIZAR_CONTEXTO);
    adherir_buffer(paquete, sizeof(uint32_t) + 32);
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

void destruir_contexto(t_contexto_cpu* contexto)
{
    list_destroy_and_destroy_elements(contexto->tabla_segmentos->segmentos, free);
    free(contexto->tabla_segmentos);
    free(contexto);
}

void destruir_contexto_parcial(t_contexto_cpu* contexto, t_log* logger)
{
    list_destroy_and_destroy_elements(contexto->tabla_segmentos->segmentos, free);
    free(contexto->tabla_segmentos);
}

void refrescar_tabla_segmentos(int socket_memoria, uint32_t pid, t_contexto_cpu* contexto, t_log* logger)
{
    t_paquete* paquete = crear_paquete(PEDIR_CONTEXTO);
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, pid);
    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = esperar_respuesta_memoria(socket_memoria, valoresCpu.idCpu, logger);
    if (respuesta == NULL) {
        perror("Se perdio la conexion con Kernel Memory al refrescar tabla de segmentos");
        exit(EXIT_FAILURE);
    }

    // Descartamos los 32 bytes de registros, no nos interesan acá
    buffer_leer_uint32(respuesta->buffer); // pc
    buffer_leer_uint8(respuesta->buffer);  // ax
    buffer_leer_uint8(respuesta->buffer);  // bx
    buffer_leer_uint8(respuesta->buffer);  // cx
    buffer_leer_uint8(respuesta->buffer);  // dx
    buffer_leer_uint32(respuesta->buffer); // eax
    buffer_leer_uint32(respuesta->buffer); // ebx
    buffer_leer_uint32(respuesta->buffer); // ecx
    buffer_leer_uint32(respuesta->buffer); // edx
    buffer_leer_uint32(respuesta->buffer); // si
    buffer_leer_uint32(respuesta->buffer); // di

    // Liberamos la tabla vieja y armamos la nueva
    list_destroy_and_destroy_elements(contexto->tabla_segmentos->segmentos, free);
    free(contexto->tabla_segmentos);

    uint32_t cantidad_segmentos = buffer_leer_uint32(respuesta->buffer);
    contexto->tabla_segmentos = malloc(sizeof(t_tabla_segmentos));
    contexto->tabla_segmentos->segmentos = list_create();

    for (uint32_t i = 0; i < cantidad_segmentos; i++) {
        t_segmento* seg = malloc(sizeof(t_segmento));
        seg->id     = buffer_leer_uint32(respuesta->buffer);
        seg->base   = buffer_leer_uint32(respuesta->buffer);
        seg->limite = buffer_leer_uint32(respuesta->buffer);
        list_add(contexto->tabla_segmentos->segmentos, seg);
    }

    eliminar_paquete(respuesta);
}