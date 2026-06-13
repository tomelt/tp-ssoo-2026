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

void enviar_syscall(t_instruccion* instr, t_registros* registros, uint32_t pid, int socket_dispatch, t_log* logger)
{
    log_info(logger, "## (%u) - Solicitó syscall: %s", pid, instr->nombre);

    switch (instr->tipo) {
        case OP_EXIT: {
            t_paquete* paquete = crear_paquete(FIN_PROCESO);
            adherir_buffer(paquete, 0);
            enviar_paquete(paquete, socket_dispatch);
            break;
        }

        case OP_SLEEP: {
            uint32_t tiempo_ms = (uint32_t) atoi(instr->arg1);
            t_paquete* paquete = crear_paquete(SLEEP_OP);
            adherir_buffer(paquete, sizeof(uint32_t));
            buffer_agregar_uint32(paquete->buffer, tiempo_ms);
            enviar_paquete(paquete, socket_dispatch);
            break;
        }

        case OP_STDIN: {
            uint32_t direccion = valor_de(registros, instr->arg1);
            uint32_t tamanio = valor_de(registros, instr->arg2);
            t_paquete* paquete = crear_paquete(STDIN_OP);
            adherir_buffer(paquete, sizeof(uint32_t) * 2);
            buffer_agregar_uint32(paquete->buffer, direccion);
            buffer_agregar_uint32(paquete->buffer, tamanio);
            enviar_paquete(paquete, socket_dispatch);
            break;
        }

        case OP_STDOUT: {
            uint32_t direccion = valor_de(registros, instr->arg1);
            uint32_t tamanio = valor_de(registros, instr->arg2);
            t_paquete* paquete = crear_paquete(STDOUT_OP);
            adherir_buffer(paquete, sizeof(uint32_t) * 2);
            buffer_agregar_uint32(paquete->buffer, direccion);
            buffer_agregar_uint32(paquete->buffer, tamanio);
            enviar_paquete(paquete, socket_dispatch);
            break;
        }

        default:
            log_warning(logger, "Syscall %s no implementada todavia", instr->nombre);
            break;
    }
}