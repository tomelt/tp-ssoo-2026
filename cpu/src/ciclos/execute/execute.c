#include "execute.h"

static uint8_t* obtener_registro_8(t_registros* reg, char* nombre) {
    if (strcmp(nombre, "AX") == 0) return &reg->ax;
    if (strcmp(nombre, "BX") == 0) return &reg->bx;
    if (strcmp(nombre, "CX") == 0) return &reg->cx;
    if (strcmp(nombre, "DX") == 0) return &reg->dx;
    return NULL;
}

static uint32_t* obtener_registro_32(t_registros* reg, char* nombre) {
    if (strcmp(nombre, "PC") == 0) return &reg->pc;
    if (strcmp(nombre, "EAX") == 0) return &reg->eax;
    if (strcmp(nombre, "EBX") == 0) return &reg->ebx;
    if (strcmp(nombre, "ECX") == 0) return &reg->ecx;
    if (strcmp(nombre, "EDX") == 0) return &reg->edx;
    if (strcmp(nombre, "SI") == 0) return &reg->si;
    if (strcmp(nombre, "DI") == 0) return &reg->di;
    return NULL;
}

static uint32_t leer_valor_registro(t_registros* reg, char* nombre) {
    uint8_t* r8 = obtener_registro_8(reg, nombre);
    if (r8 != NULL) return *r8;

    uint32_t* r32 = obtener_registro_32(reg, nombre);
    if (r32 != NULL) return *r32;

    return 0;
}

static void escribir_valor_registro(t_registros* reg, char* nombre, uint32_t valor) {
    uint8_t* r8 = obtener_registro_8(reg, nombre);
    if (r8 != NULL) {
        *r8 = (uint8_t)valor;
        return;
    }

    uint32_t* r32 = obtener_registro_32(reg, nombre);
    if (r32 != NULL) {
        *r32 = valor;
    }
}

t_resultado_execute execute(t_instruccion* inst, t_registros* registros, t_log* logger, uint32_t pid, bool* pc_modificado) {
    char* op = inst->instruccion;
    *pc_modificado = false;

    if (strcmp(op, "NOOP") == 0) {
        log_info(logger, "## PID: %u - Ejecutando: NOOP", pid);
    }
    else if (strcmp(op, "SET") == 0) {
        uint32_t valor = atoi(inst->param2);
        escribir_valor_registro(registros, inst->param1, valor);
        log_info(logger, "## PID: %u - Ejecutando: SET - %s %s", pid, inst->param1, inst->param2);

        if (strcmp(inst->param1, "PC") == 0) {
            *pc_modificado = true;
        }
    }
    else if (strcmp(op, "SUM") == 0) {
        uint32_t val_dest = leer_valor_registro(registros, inst->param1);
        uint32_t val_orig = leer_valor_registro(registros, inst->param2);
        escribir_valor_registro(registros, inst->param1, val_dest + val_orig);
        log_info(logger, "## PID: %u - Ejecutando: SUM - %s %s", pid, inst->param1, inst->param2);
    }
    else if (strcmp(op, "SUB") == 0) {
        uint32_t val_dest = leer_valor_registro(registros, inst->param1);
        uint32_t val_orig = leer_valor_registro(registros, inst->param2);
        escribir_valor_registro(registros, inst->param1, val_dest - val_orig);
        log_info(logger, "## PID: %u - Ejecutando: SUB - %s %s", pid, inst->param1, inst->param2);
    }
    else if (strcmp(op, "JNZ") == 0) {
        uint32_t valor = leer_valor_registro(registros, inst->param1);
        log_info(logger, "## PID: %u - Ejecutando: JNZ - %s %s", pid, inst->param1, inst->param2);
        if (valor != 0) {
            registros->pc = atoi(inst->param2);
            *pc_modificado = true;
        }
    }
    else {
        log_info(logger, "## PID: %u - Ejecutando: %s - %s %s", pid, op,
            inst->param1 ? inst->param1 : "",
            inst->param2 ? inst->param2 : "");
        return SYSCALL_DETECTADA;
    }

    return SEGUIR_EJECUTANDO;
}