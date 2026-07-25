#include "execute.h"
#include <string.h>
#include <stdbool.h>
#include <sticks/sticks.h>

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

// ---- helpers para hablar con Kernel Memory (LEER_MEMORIA / ESCRIBIR_MEMORIA) ----

static bool leer_memoria_fisica(uint32_t pid, uint32_t dir_fisica,
                                uint32_t tamanio, void* destino, t_log* logger)
{
    uint32_t bytes_procesados = 0;

    while (bytes_procesados < tamanio) {
        uint32_t dir_actual = dir_fisica + bytes_procesados;
        t_stick_cpu* stick = buscar_stick_por_direccion(dir_actual);
        if (stick == NULL) {
            log_error(logger, "No hay stick que cubra la dir fisica %u", dir_actual);
            return false;
        }

        uint32_t offset_interno = dir_actual - stick->base;
        uint32_t espacio_disponible = stick->limite - dir_actual;
        uint32_t bytes_restantes = tamanio - bytes_procesados;
        uint32_t a_procesar = bytes_restantes < espacio_disponible ? bytes_restantes : espacio_disponible;

        t_paquete* pedido = crear_paquete(LEER_STICK);
        adherir_buffer(pedido, sizeof(uint32_t) * 2);
        buffer_agregar_uint32(pedido->buffer, offset_interno);
        buffer_agregar_uint32(pedido->buffer, a_procesar);
        enviar_paquete(pedido, stick->socket);

        t_paquete* respuesta = recibir_paquete(stick->socket);
        if (respuesta == NULL || respuesta->opcode != LECTURA_STICK_OK) {
            log_error(logger, "Error leyendo del stick en dir %u", dir_actual);
            if (respuesta != NULL) eliminar_paquete(respuesta);
            return false;
        }
        leer_de_buffer(respuesta->buffer, (char*)destino + bytes_procesados, a_procesar);
        eliminar_paquete(respuesta);

        bytes_procesados += a_procesar;
    }
    return true;
}

static bool escribir_memoria_fisica(uint32_t pid, uint32_t dir_fisica,
                                     uint32_t tamanio, void* origen, t_log* logger)
{
    uint32_t bytes_procesados = 0;

    while (bytes_procesados < tamanio) {
        uint32_t dir_actual = dir_fisica + bytes_procesados;
        t_stick_cpu* stick = buscar_stick_por_direccion(dir_actual);
        if (stick == NULL) {
            log_error(logger, "No hay stick que cubra la dir fisica %u", dir_actual);
            return false;
        }

        uint32_t offset_interno = dir_actual - stick->base;
        uint32_t espacio_disponible = stick->limite - dir_actual;
        uint32_t bytes_restantes = tamanio - bytes_procesados;
        uint32_t a_procesar = bytes_restantes < espacio_disponible ? bytes_restantes : espacio_disponible;

        t_paquete* pedido = crear_paquete(ESCRIBIR_STICK);
        adherir_buffer(pedido, sizeof(uint32_t) * 2 + a_procesar);
        buffer_agregar_uint32(pedido->buffer, offset_interno);
        buffer_agregar_uint32(pedido->buffer, a_procesar);
        agregar_a_buffer(pedido->buffer, (char*)origen + bytes_procesados, a_procesar);
        enviar_paquete(pedido, stick->socket);

        t_paquete* respuesta = recibir_paquete(stick->socket);
        if (respuesta == NULL || respuesta->opcode != ESCRITURA_STICK_OK) {
            log_error(logger, "Error escribiendo al stick en dir %u", dir_actual);
            if (respuesta != NULL) eliminar_paquete(respuesta);
            return false;
        }
        eliminar_paquete(respuesta);

        bytes_procesados += a_procesar;
    }
    return true;
}

// ---- MOV_IN / MOV_OUT / COPY_MEM ----

static uint32_t tamanio_de_registro(char* nombre) {
    // AX, BX, CX, DX → 1 byte; EAX/EBX/ECX/EDX, SI, DI → 4 bytes
    return (strlen(nombre) == 2 && nombre[1] == 'X') ? 1 : 4;
}

static t_resultado_execute ejecutar_mov_in(t_instruccion* instr, t_registros* r,
                                            t_tabla_segmentos* tabla, uint32_t tam_max_segmento,
                                            uint32_t pid, int socket_memoria, t_log* logger)
{
    uint32_t dir_fisica;
    uint32_t tamanio_acceso = tamanio_de_registro(instr->arg1);
    if (traducir_direccion(r->si, tamanio_acceso, tabla, tam_max_segmento, &dir_fisica) == TRADUCCION_SEG_FAULT) {
        return SEG_FAULT;
    }
    uint32_t valor = 0;
    if (!leer_memoria_fisica(pid, dir_fisica, tamanio_acceso, &valor, logger)) {
        return SEG_FAULT;
    }
    log_info(logger, "PID: %u - Acción: LEER - Dirección Física: %u - Valor: %u", pid, dir_fisica, valor);
    uint32_t* destino = registro_32(r, instr->arg1);
    if (destino != NULL) { *destino = valor; }
    else {
        uint8_t* destino8 = registro_8(r, instr->arg1);
        if (destino8 != NULL) *destino8 = (uint8_t) valor;
    }
    return SIGUIENTE_NORMAL;
}

static t_resultado_execute ejecutar_mov_out(t_instruccion* instr, t_registros* r,
                                             t_tabla_segmentos* tabla, uint32_t tam_max_segmento,
                                             uint32_t pid, int socket_memoria, t_log* logger)
{
    uint32_t dir_fisica;
    uint32_t tamanio_acceso = tamanio_de_registro(instr->arg1);
    if (traducir_direccion(r->di, tamanio_acceso, tabla, tam_max_segmento, &dir_fisica) == TRADUCCION_SEG_FAULT) {
        return SEG_FAULT;
    }
    uint32_t valor = 0;
    if (!valor_registro(r, instr->arg1, &valor)) {
        log_warning(logger, "MOV_OUT: registro desconocido %s", instr->arg1);
        return SIGUIENTE_NORMAL;
    }
    if (!escribir_memoria_fisica(pid, dir_fisica, tamanio_acceso, &valor, logger)) {
        return SEG_FAULT;
    }
    log_info(logger, "PID: %u - Acción: ESCRIBIR - Dirección Física: %u - Valor: %u", pid, dir_fisica, valor);
    return SIGUIENTE_NORMAL;
}

static t_resultado_execute ejecutar_copy_mem(t_instruccion* instr, t_registros* r,
                                              t_tabla_segmentos* tabla, uint32_t tam_max_segmento,
                                              uint32_t pid, int socket_memoria, t_log* logger)
{
    uint32_t tamanio = 0;
    if (!valor_registro(r, instr->arg1, &tamanio)) {
        log_warning(logger, "COPY_MEM: registro de tamaño desconocido %s", instr->arg1);
        return SIGUIENTE_NORMAL;
    }
    uint32_t dir_fisica_origen, dir_fisica_destino;
    if (traducir_direccion(r->si, tamanio, tabla, tam_max_segmento, &dir_fisica_origen) == TRADUCCION_SEG_FAULT) {
        return SEG_FAULT;
    }
    if (traducir_direccion(r->di, tamanio, tabla, tam_max_segmento, &dir_fisica_destino) == TRADUCCION_SEG_FAULT) {
        return SEG_FAULT;
    }
    void* buffer_temporal = malloc(tamanio);
    bool ok_lectura = leer_memoria_fisica(pid, dir_fisica_origen, tamanio, buffer_temporal, logger);
    if (!ok_lectura) {
        free(buffer_temporal);
        return SEG_FAULT;
    }
    bool ok_escritura = escribir_memoria_fisica(pid, dir_fisica_destino, tamanio, buffer_temporal, logger);
    free(buffer_temporal);
    if (!ok_escritura) {
        return SEG_FAULT;
    }
    log_info(logger, "PID: %u - COPY_MEM - Origen: %u - Destino: %u - Tamaño: %u",
        pid, dir_fisica_origen, dir_fisica_destino, tamanio);
    return SIGUIENTE_NORMAL;
}

t_resultado_execute ejecutar_instruccion(t_instruccion* instr, t_registros* registros,
                                          t_tabla_segmentos* tabla_segmentos, uint32_t tam_max_segmento,
                                          uint32_t pid, int socket_memoria, int socket_dispatch, t_log* logger)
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

        case OP_MOV_IN:
            return ejecutar_mov_in(instr, registros, tabla_segmentos, tam_max_segmento, pid, socket_memoria, logger);

        case OP_MOV_OUT:
            return ejecutar_mov_out(instr, registros, tabla_segmentos, tam_max_segmento, pid, socket_memoria, logger);

        case OP_COPY_MEM:
            return ejecutar_copy_mem(instr, registros, tabla_segmentos, tam_max_segmento, pid, socket_memoria, logger);

        case OP_EXIT:
        case OP_SLEEP:
        case OP_STDIN:
        case OP_STDOUT:
        case OP_MEM_ALLOC:
        case OP_MEM_FREE:
        case OP_MUTEX_CREATE:
        case OP_MUTEX_LOCK:
        case OP_MUTEX_UNLOCK:
        case OP_INIT_PROC:
            return ES_SYSCALL;

        default:
            log_warning(logger, "## PID: %u - Instruccion desconocida: %s", pid, instr->nombre);
            return SIGUIENTE_NORMAL;
    }
}