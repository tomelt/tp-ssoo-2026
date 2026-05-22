#include "ciclo.h"

#include "ciclo.h"

char* fetch(uint32_t pid, uint32_t pc, int socket_memoria, t_log* logger) {
    log_info(logger, "## PID: %u - FETCH - Program Counter: %u", pid, pc);

    t_paquete* pedido = crear_paquete(PEDIR_INSTRUCCION);
    adherir_buffer(pedido, sizeof(uint32_t) * 2);
    buffer_agregar_uint32(pedido->buffer, pid);
    buffer_agregar_uint32(pedido->buffer, pc);
    enviar_paquete(pedido, socket_memoria);

    t_paquete* respuesta = recibir_paquete(socket_memoria);
    if (respuesta == NULL) {
        log_error(logger, "Se desconecto Kernel Memory durante fetch");
        return NULL;
    }

    uint32_t longitud = buffer_leer_uint32(respuesta->buffer);
    char* instruccion = buffer_leer_string(respuesta->buffer, longitud);
    eliminar_paquete(respuesta);

    return instruccion;
}

bool check_interrupt(int socket_interrupt, t_log* logger) {
    struct pollfd pfd = { .fd = socket_interrupt, .events = POLLIN };

    if (poll(&pfd, 1, 0) > 0) {
        t_paquete* interrupcion = recibir_paquete(socket_interrupt);
        if (interrupcion != NULL) {
            if (interrupcion->opcode == INTERRUPCION_FIN_QUANTUM) {
                log_info(logger, "## Interrupción recibida");
                eliminar_paquete(interrupcion);
                return true;
            }
            eliminar_paquete(interrupcion);
        }
    }

    return false;
}

void enviar_fin_proceso(int socket_dispatch, uint32_t pid, uint32_t pc) {
    t_paquete* resp = crear_paquete(FIN_PROCESO);
    adherir_buffer(resp, sizeof(uint32_t) * 2);
    buffer_agregar_uint32(resp->buffer, pid);
    buffer_agregar_uint32(resp->buffer, pc);
    enviar_paquete(resp, socket_dispatch);
}

void enviar_fin_quantum(int socket_dispatch, uint32_t pid, uint32_t pc) {
    t_paquete* resp = crear_paquete(CPU_FIN_QUANTUM);
    adherir_buffer(resp, sizeof(uint32_t) * 2);
    buffer_agregar_uint32(resp->buffer, pid);
    buffer_agregar_uint32(resp->buffer, pc);
    enviar_paquete(resp, socket_dispatch);
}

void ejecutar_ciclo(uint32_t pid, t_registros* registros, int socket_memoria, int socket_dispatch, int socket_interrupt, t_log* logger) {

    bool ejecutando = true;

    while (ejecutando) {
        // FETCH
        char* linea = fetch(pid, registros->pc, socket_memoria, logger);
        if (linea == NULL) break;

        // DECODE
        t_instruccion* inst = decode(linea);
        free(linea);

        // EXECUTE
        bool pc_modificado = false;
        t_resultado_execute resultado = execute(inst, registros, logger, pid, &pc_modificado);

    if (resultado == SYSCALL_DETECTADA) {
    if (!pc_modificado) {
        registros->pc++;  // avanzar ANTES de salir
    }

    if (strcmp(inst->instruccion, "EXIT") == 0) {
        enviar_fin_proceso(socket_dispatch, pid, registros->pc);
    }
    else if (strcmp(inst->instruccion, "SLEEP") == 0) {
        uint32_t tiempo = atoi(inst->param1);
        t_paquete* paq = crear_paquete(SLEEP_OP);
        adherir_buffer(paq, sizeof(uint32_t) * 2);
        buffer_agregar_uint32(paq->buffer, pid);
        buffer_agregar_uint32(paq->buffer, tiempo);
        enviar_paquete(paq, socket_dispatch);
        log_info(logger, "## PID: %u - Syscall: SLEEP %u", pid, tiempo);
    }
    else if (strcmp(inst->instruccion, "STDIN") == 0) {
    uint32_t direccion = atoi(inst->param1);
    uint32_t tamanio = atoi(inst->param2);
    t_paquete* paq = crear_paquete(STDIN_OP);
    adherir_buffer(paq, sizeof(uint32_t) * 3);
    buffer_agregar_uint32(paq->buffer, pid);
    buffer_agregar_uint32(paq->buffer, direccion);
    buffer_agregar_uint32(paq->buffer, tamanio);
    enviar_paquete(paq, socket_dispatch);
    log_info(logger, "## PID: %u - Syscall: STDIN dir=%u tam=%u", pid, direccion, tamanio);
}
    else if (strcmp(inst->instruccion, "STDOUT") == 0) {
    uint32_t direccion = atoi(inst->param1);
    uint32_t tamanio = atoi(inst->param2);
    t_paquete* paq = crear_paquete(STDOUT_OP);
    adherir_buffer(paq, sizeof(uint32_t) * 3);
    buffer_agregar_uint32(paq->buffer, pid);
    buffer_agregar_uint32(paq->buffer, direccion);
    buffer_agregar_uint32(paq->buffer, tamanio);
    enviar_paquete(paq, socket_dispatch);
    log_info(logger, "## PID: %u - Syscall: STDOUT dir=%u tam=%u", pid, direccion, tamanio);
}
    else {
        log_warning(logger, "## PID: %u - Syscall desconocida: %s", pid, inst->instruccion);
        enviar_fin_proceso(socket_dispatch, pid, registros->pc);
    }

    liberar_instruccion(inst);
    break;
}

        liberar_instruccion(inst);

        // Incrementar PC si no fue modificado por la instruccion
        if (!pc_modificado) {
            registros->pc++;
        }

        // CHECK INTERRUPT
        if (check_interrupt(socket_interrupt, logger)) {
            enviar_fin_quantum(socket_dispatch, pid, registros->pc);
            break;
        }
    }
}

void pedir_contexto(uint32_t pid, t_registros* registros, int socket_memoria, t_log* logger) {
    // Pido el contexto
    t_paquete* pedido = crear_paquete(PEDIR_CONTEXTO);
    adherir_buffer(pedido, sizeof(uint32_t));
    buffer_agregar_uint32(pedido->buffer, pid);
    enviar_paquete(pedido, socket_memoria);

    // Recibo los registros
    t_paquete* respuesta = recibir_paquete(socket_memoria);
    if (respuesta == NULL) {
        log_error(logger, "Se desconecto Kernel Memory pidiendo contexto");
        return;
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

void devolver_contexto(uint32_t pid, t_registros* registros, int socket_memoria, t_log* logger) {
    t_paquete* paquete = crear_paquete(ACTUALIZAR_CONTEXTO);
    adherir_buffer(paquete, 
        sizeof(uint32_t)              // PID
        + sizeof(uint32_t)            // PC
        + sizeof(uint8_t) * 4         // AX, BX, CX, DX
        + sizeof(uint32_t) * 7);      // EAX, EBX, ECX, EDX, SI, DI + espacio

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