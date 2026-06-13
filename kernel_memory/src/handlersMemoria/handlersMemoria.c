#include "handlersMemoria.h"

#define MEMORIA_LIBRE_FAKE 4096

void handle_crear_proceso(t_buffer* buffer, int socket_cliente, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    uint32_t longitud = buffer_leer_uint32(buffer);
    char* path = buffer_leer_string(buffer, longitud);

    crear_contexto(pid);
    crear_proceso(pid, path);
    
    log_info(logger, "## PID: %d - Proceso Creado", pid);
    
    free(path);

    t_paquete* resp = crear_paquete(PROCESO_CREADO_OK);
    adherir_buffer(resp, 0);
    enviar_paquete(resp, socket_cliente);
}

void handle_pedir_instruccion(int socket_cliente, t_buffer* buffer, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    uint32_t pc = buffer_leer_uint32(buffer);
    char* instruccion = obtener_instruccion(pid, pc);

    char* a_enviar = (instruccion == NULL) ? "EXIT" : instruccion;

    log_info(logger,"## PID: %d - Obtener instrucción: %d - Instrucción: %s",pid,pc,instruccion);

    t_paquete* resp = crear_paquete(RESPUESTA_INSTRUCCION);
    adherir_buffer(resp, sizeof(uint32_t) + strlen(a_enviar) + 1);
    buffer_agregar_string(resp->buffer, a_enviar);
    enviar_paquete(resp, socket_cliente);
}

void handle_pedir_contexto(int socket_cliente, t_buffer* buffer, t_log* logger) {
    uint32_t pid = buffer_leer_uint32(buffer);
    t_contexto_ejecucion* ctx = obtener_contexto(pid);

    if(ctx == NULL) {
        log_warning(logger, "No existe contexto para el proceso %d", pid);
        return;
    }

    t_paquete* resp = crear_paquete(RESPUESTA_CONTEXTO);
    adherir_buffer(resp, 32); // PC(4) + AX,BX,CX,DX(1 c/u) + EAX,EBX,ECX,EDX(4 c/u) + SI,DI(4 c/u)
    buffer_agregar_uint32(resp->buffer, ctx->registros.pc);
    buffer_agregar_uint8(resp->buffer, ctx->registros.ax);
    buffer_agregar_uint8(resp->buffer, ctx->registros.bx);
    buffer_agregar_uint8(resp->buffer, ctx->registros.cx);
    buffer_agregar_uint8(resp->buffer, ctx->registros.dx);
    buffer_agregar_uint32(resp->buffer, ctx->registros.eax);
    buffer_agregar_uint32(resp->buffer, ctx->registros.ebx);
    buffer_agregar_uint32(resp->buffer, ctx->registros.ecx);
    buffer_agregar_uint32(resp->buffer, ctx->registros.edx);
    buffer_agregar_uint32(resp->buffer, ctx->registros.si);
    buffer_agregar_uint32(resp->buffer, ctx->registros.di);
    enviar_paquete(resp, socket_cliente);
}

void handle_actualizar_contexto(t_buffer* buffer) {
    t_contexto_ejecucion nuevo_ctx;
    nuevo_ctx.pid = buffer_leer_uint32(buffer);
    nuevo_ctx.registros.pc = buffer_leer_uint32(buffer);
    nuevo_ctx.registros.ax = buffer_leer_uint8(buffer);
    nuevo_ctx.registros.bx = buffer_leer_uint8(buffer);
    nuevo_ctx.registros.cx = buffer_leer_uint8(buffer);
    nuevo_ctx.registros.dx = buffer_leer_uint8(buffer);
    nuevo_ctx.registros.eax = buffer_leer_uint32(buffer);
    nuevo_ctx.registros.ebx = buffer_leer_uint32(buffer);
    nuevo_ctx.registros.ecx = buffer_leer_uint32(buffer);
    nuevo_ctx.registros.edx = buffer_leer_uint32(buffer);
    nuevo_ctx.registros.si = buffer_leer_uint32(buffer);
    nuevo_ctx.registros.di = buffer_leer_uint32(buffer);

    actualizar_contexto(&nuevo_ctx);
}

void handle_memoria_libre(int socket_cliente) {
    t_paquete* resp = crear_paquete(RESPUESTA_ESPACIO_LIBRE);
    adherir_buffer(resp, sizeof(uint32_t));
    buffer_agregar_uint32(resp->buffer, MEMORIA_LIBRE_FAKE);
    enviar_paquete(resp, socket_cliente);
}

void handle_lectura_mock(int socket_cliente, t_buffer* buffer) {
    buffer_leer_uint32(buffer); // pid (no usado por ahora)
    buffer_leer_uint32(buffer); // direccion logica (no usada por ahora)
    uint32_t tamanio = buffer_leer_uint32(buffer);

    t_paquete* resp = crear_paquete(LECTURA_OK);
    adherir_buffer(resp, tamanio);
    if (tamanio > 0) {
        memset(resp->buffer->stream, 0, tamanio);
    }
    enviar_paquete(resp, socket_cliente);
}

void handle_escritura_mock(int socket_cliente) {
    t_paquete* resp = crear_paquete(ESCRITURA_OK);
    adherir_buffer(resp, 0);
    enviar_paquete(resp, socket_cliente);
}