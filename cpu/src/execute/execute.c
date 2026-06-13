#include "execute.h"
#include <string.h>
#include <stdbool.h>

static uint8_t* registro_8(t_registros* r, char* nombre)
{
    if (strcmp(nombre, "AX") == 0) return &r->ax;
    if (strcmp(nombre, "BX") == 0) return &r->bx;
    if (strcmp(nombre, "CX") == 0) return &r->cx;
    if (strcmp(nombre, "DX") == 0) return &r->dx;
    return NULL;
}

static uint32_t* registro_32(t_registros* r, char* nombre)
{
    if (strcmp(nombre, "PC") == 0)  return &r->pc;
    if (strcmp(nombre, "EAX") == 0) return &r->eax;
    if (strcmp(nombre, "EBX") == 0) return &r->ebx;
    if (strcmp(nombre, "ECX") == 0) return &r->ecx;
    if (strcmp(nombre, "EDX") == 0) return &r->edx;
    if (strcmp(nombre, "SI") == 0)  return &r->si;
    if (strcmp(nombre, "DI") == 0)  return &r->di;
    return NULL;
}

static bool valor_registro(t_registros* r, char* nombre, uint32_t* valor)
{
    uint8_t* r8 = registro_8(r, nombre);
    if (r8 != NULL) { *valor = *r8; return true; }

    uint32_t* r32 = registro_32(r, nombre);
    if (r32 != NULL) { *valor = *r32; return true; }

    return false;
}

static void ejecutar_set(t_instruccion* instr, t_registros* r, t_log* logger)
{
    uint8_t* d8 = registro_8(r, instr->arg1);
    if (d8 != NULL) { *d8 = (uint8_t) atoi(instr->arg2); return; }

    uint32_t* d32 = registro_32(r, instr->arg1);
    if (d32 != NULL) { *d32 = (uint32_t) atoi(instr->arg2); return; }

    log_warning(logger, "SET: registro desconocido %s", instr->arg1);
}

static void ejecutar_sum(t_instruccion* instr, t_registros* r, t_log* logger)
{
    uint8_t *d8 = registro_8(r, instr->arg1), *o8 = registro_8(r, instr->arg2);
    if (d8 != NULL && o8 != NULL) { *d8 = *d8 + *o8; return; }

    uint32_t *d32 = registro_32(r, instr->arg1), *o32 = registro_32(r, instr->arg2);
    if (d32 != NULL && o32 != NULL) { *d32 = *d32 + *o32; return; }

    log_warning(logger, "SUM: registros invalidos %s %s", instr->arg1, instr->arg2);
}

static void ejecutar_sub(t_instruccion* instr, t_registros* r, t_log* logger)
{
    uint8_t *d8 = registro_8(r, instr->arg1), *o8 = registro_8(r, instr->arg2);
    if (d8 != NULL && o8 != NULL) { *d8 = *d8 - *o8; return; }

    uint32_t *d32 = registro_32(r, instr->arg1), *o32 = registro_32(r, instr->arg2);
    if (d32 != NULL && o32 != NULL) { *d32 = *d32 - *o32; return; }

    log_warning(logger, "SUB: registros invalidos %s %s", instr->arg1, instr->arg2);
}

t_resultado_execute ejecutar_instruccion(t_instruccion* instr, t_registros* registros, uint32_t pid, t_log* logger)
{
    switch (instr->tipo) {

        case OP_NOOP:
            return SIGUIENTE_NORMAL;

        case OP_SET:
            ejecutar_set(instr, registros, logger);
            if (strcmp(instr->arg1, "PC") == 0) return SIGUIENTE_SALTO;
            return SIGUIENTE_NORMAL;

        case OP_SUM:
            ejecutar_sum(instr, registros, logger);
            return SIGUIENTE_NORMAL;

        case OP_SUB:
            ejecutar_sub(instr, registros, logger);
            return SIGUIENTE_NORMAL;

        case OP_JNZ: {
            uint32_t valor = 0;
            if (valor_registro(registros, instr->arg1, &valor) && valor != 0) {
                registros->pc = (uint32_t) atoi(instr->arg2);
                return SIGUIENTE_SALTO;
            }
            return SIGUIENTE_NORMAL;
        }

        case OP_EXIT:
            return ES_SYSCALL;

        case OP_SLEEP:
        case OP_STDIN:
        case OP_STDOUT:
        case OP_INIT_PROC:
        case OP_MEM_ALLOC:
        case OP_MEM_FREE:
        case OP_MUTEX_CREATE:
        case OP_MUTEX_LOCK:
        case OP_MUTEX_UNLOCK:
        case OP_MOV_IN:
        case OP_MOV_OUT:
        case OP_COPY_MEM:
            log_warning(logger, "## PID: %u - %s: pendiente de implementar (etapa siguiente)", pid, instr->nombre);
            return SIGUIENTE_NORMAL;

        default:
            log_warning(logger, "## PID: %u - Instruccion desconocida: %s", pid, instr->nombre);
            return SIGUIENTE_NORMAL;
    }
}