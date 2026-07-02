#include "./syscall.h"
#include <string.h>
#include <stdlib.h>

static uint32_t valor_de(t_registros* r, char* nombre)
{
    if (strcmp(nombre, "AX") == 0)  return r->ax;
    if (strcmp(nombre, "BX") == 0)  return r->bx;
    if (strcmp(nombre, "CX") == 0)  return r->cx;
    if (strcmp(nombre, "DX") == 0)  return r->dx;
    if (strcmp(nombre, "EAX") == 0) return r->eax;
    if (strcmp(nombre, "EBX") == 0) return r->ebx;
    if (strcmp(nombre, "ECX") == 0) return r->ecx;
    if (strcmp(nombre, "EDX") == 0) return r->edx;
    if (strcmp(nombre, "SI") == 0)  return r->si;
    if (strcmp(nombre, "DI") == 0)  return r->di;
    return 0;
}

t_tipo_syscall enviar_syscall(t_instruccion* instr, t_registros* registros, uint32_t pid, int socket_dispatch, t_log* logger)
{
    log_info(logger, "## (%u) - Solicitó syscall: %s", pid, instr->nombre);

    switch (instr->tipo) {

        case OP_EXIT: {
            t_paquete* paquete = crear_paquete(FIN_PROCESO);
            adherir_buffer(paquete, 0);
            enviar_paquete(paquete, socket_dispatch);
            return SYSCALL_LIBERA_CPU;
        }

        case OP_SLEEP: {
            uint32_t tiempo_ms = (uint32_t) atoi(instr->arg1);
            t_paquete* paquete = crear_paquete(SLEEP_OP);
            adherir_buffer(paquete, sizeof(uint32_t));
            buffer_agregar_uint32(paquete->buffer, tiempo_ms);
            enviar_paquete(paquete, socket_dispatch);
            return SYSCALL_LIBERA_CPU;
        }

        case OP_STDIN: {
            uint32_t direccion = valor_de(registros, instr->arg1);
            uint32_t tamanio = valor_de(registros, instr->arg2);
            t_paquete* paquete = crear_paquete(STDIN_OP);
            adherir_buffer(paquete, sizeof(uint32_t) * 2);
            buffer_agregar_uint32(paquete->buffer, direccion);
            buffer_agregar_uint32(paquete->buffer, tamanio);
            enviar_paquete(paquete, socket_dispatch);
            return SYSCALL_LIBERA_CPU;
        }

        case OP_STDOUT: {
            uint32_t direccion = valor_de(registros, instr->arg1);
            uint32_t tamanio = valor_de(registros, instr->arg2);
            t_paquete* paquete = crear_paquete(STDOUT_OP);
            adherir_buffer(paquete, sizeof(uint32_t) * 2);
            buffer_agregar_uint32(paquete->buffer, direccion);
            buffer_agregar_uint32(paquete->buffer, tamanio);
            enviar_paquete(paquete, socket_dispatch);
            return SYSCALL_LIBERA_CPU;
        }

        case OP_MEM_ALLOC: {
            uint32_t id_segmento = (uint32_t) atoi(instr->arg1);
            uint32_t tamanio = (uint32_t) atoi(instr->arg2);
            t_paquete* paquete = crear_paquete(MEM_ALLOC_OP);
            adherir_buffer(paquete, sizeof(uint32_t) * 2);
            buffer_agregar_uint32(paquete->buffer, id_segmento);
            buffer_agregar_uint32(paquete->buffer, tamanio);
            enviar_paquete(paquete, socket_dispatch);
            return SYSCALL_SINCRONICA;
        }

        case OP_MEM_FREE: {
            uint32_t id_segmento = (uint32_t) atoi(instr->arg1);
            t_paquete* paquete = crear_paquete(MEM_FREE_OP);
            adherir_buffer(paquete, sizeof(uint32_t));
            buffer_agregar_uint32(paquete->buffer, id_segmento);
            enviar_paquete(paquete, socket_dispatch);
            return SYSCALL_SINCRONICA;
        }

        case OP_MUTEX_CREATE: {
            uint32_t longitud = strlen(instr->arg1) + 1;
            t_paquete* paquete = crear_paquete(MUTEX_CREATE_OP);
            adherir_buffer(paquete, sizeof(uint32_t) + longitud);
            buffer_agregar_string(paquete->buffer, instr->arg1);
            enviar_paquete(paquete, socket_dispatch);
            return SYSCALL_SINCRONICA;
        }

        case OP_MUTEX_LOCK: {
            uint32_t longitud = strlen(instr->arg1) + 1;
            t_paquete* paquete = crear_paquete(MUTEX_LOCK_OP);
            adherir_buffer(paquete, sizeof(uint32_t) + longitud);
            buffer_agregar_string(paquete->buffer, instr->arg1);
            enviar_paquete(paquete, socket_dispatch);
            return SYSCALL_SINCRONICA;
        }

        case OP_MUTEX_UNLOCK: {
            uint32_t longitud = strlen(instr->arg1) + 1;
            t_paquete* paquete = crear_paquete(MUTEX_UNLOCK_OP);
            adherir_buffer(paquete, sizeof(uint32_t) + longitud);
            buffer_agregar_string(paquete->buffer, instr->arg1);
            enviar_paquete(paquete, socket_dispatch);
            return SYSCALL_SINCRONICA;
        }

        case OP_INIT_PROC: {
            uint32_t prioridad = (uint32_t) atoi(instr->arg2);
            t_paquete* paquete = crear_paquete(INIT_PROC_OP);
            uint32_t longitud_path = strlen(instr->arg1) + 1;
            adherir_buffer(paquete, sizeof(uint32_t) + longitud_path + sizeof(uint32_t));
            buffer_agregar_string(paquete->buffer, instr->arg1);
            buffer_agregar_uint32(paquete->buffer, prioridad);
            enviar_paquete(paquete, socket_dispatch);
            return SYSCALL_LIBERA_CPU;
        }

        default:
            log_warning(logger, "Syscall %s no implementada todavia", instr->nombre);
            return SYSCALL_LIBERA_CPU;
    }
}