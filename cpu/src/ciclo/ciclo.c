#include "ciclo.h"
#include "../decode/decode.h"
#include "../execute/execute.h"
#include "../syscall/syscall.h"
#include "../memoria/memoria.h"
#include <sys/socket.h>
#include <stdlib.h>

static int hay_interrupcion(int socket_interrupt)
{
    char peek;
    return recv(socket_interrupt, &peek, 1, MSG_PEEK | MSG_DONTWAIT) > 0;
}

void ejecutar_proceso(uint32_t pid, t_contexto_cpu* contexto, uint32_t tam_max_segmento,
                       int socket_memoria, int socket_dispatch, int socket_interrupt, t_log* logger)
{
    t_registros* registros = &contexto->registros;

    while (1) {
        char* instruccion_str = pedir_instruccion(socket_memoria, pid, registros->pc, logger);

        t_instruccion* instr = decodificar(instruccion_str);
        free(instruccion_str);

        log_info(logger, "## PID: %u - Ejecutando: %s - %s %s %s",
            pid, instr->nombre,
            instr->arg1 ? instr->arg1 : "",
            instr->arg2 ? instr->arg2 : "",
            instr->arg3 ? instr->arg3 : "");

        t_resultado_execute resultado = ejecutar_instruccion(
            instr, registros, contexto->tabla_segmentos, tam_max_segmento,
            pid, socket_memoria, socket_dispatch, logger);

        if (resultado == ES_SYSCALL) {
            registros->pc++;
            actualizar_contexto(socket_memoria, pid, registros);

            t_tipo_instruccion tipo_instr = instr->tipo;
            t_tipo_syscall tipo = enviar_syscall(instr, registros, pid, socket_dispatch, logger);
            destruir_instruccion(instr);

            if (tipo == SYSCALL_LIBERA_CPU) {
                return;
            }

            t_paquete* respuesta = recibir_paquete(socket_dispatch);
            if (respuesta == NULL) {
                log_error(logger, "Se perdio la conexion con Kernel Scheduler tras syscall sincronica");
                return;
            }

            t_opcode opcode_respuesta = respuesta->opcode;

            bool mutex_bloqueado =
                opcode_respuesta == MUTEX_BLOQUEADO;

            bool memoria_ok =
                opcode_respuesta == MEM_ALLOC_OK ||
                opcode_respuesta == MEM_FREE_OK;

            bool memoria_error =
                opcode_respuesta == MEM_ALLOC_ERROR ||
                opcode_respuesta == MEM_FREE_ERROR;

            if (mutex_bloqueado) {
                eliminar_paquete(respuesta);
                return;
            }

            if (memoria_error) {
                log_warning(logger,
                            "PID: %u - La syscall de memoria falló, pero el proceso continúa",
                            pid);
                eliminar_paquete(respuesta);
                continue;
            }

            if (memoria_ok && (tipo_instr == OP_MEM_ALLOC || tipo_instr == OP_MEM_FREE)) {
                refrescar_tabla_segmentos(socket_memoria, pid, contexto);
            }

            eliminar_paquete(respuesta);

            continue;
        }

        if (resultado == SEG_FAULT) {
            registros->pc++;
            actualizar_contexto(socket_memoria, pid, registros);
            t_paquete* paquete = crear_paquete(SEG_FAULT_OP);
            adherir_buffer(paquete, sizeof(uint32_t));
            buffer_agregar_uint32(paquete->buffer, pid);
            enviar_paquete(paquete, socket_dispatch);
            destruir_instruccion(instr);
            return;
        }

        if (resultado == SIGUIENTE_NORMAL) {
            registros->pc++;
        }

        destruir_instruccion(instr);

        if (hay_interrupcion(socket_interrupt)) {
            t_paquete* interrupcion = recibir_paquete(socket_interrupt);

            if (interrupcion == NULL) {
                log_error(logger, "Se perdió la conexión con Kernel Scheduler por socket interrupt");
                return;
            }

            log_info(logger, "## Interrupción recibida");

            actualizar_contexto(socket_memoria, pid, registros);

            t_opcode respuesta_opcode;

            switch (interrupcion->opcode) {
                case INTERRUPCION_PRIORIDAD:
                    respuesta_opcode = CPU_DESALOJO_PRIORIDAD;
                    break;

                case INTERRUPCION_FIN_QUANTUM:
                case INICIAR_COMPACTACION:
                default:
                    respuesta_opcode = CPU_FIN_QUANTUM;
                    break;
            }

            t_paquete* paquete = crear_paquete(respuesta_opcode);
            adherir_buffer(paquete, sizeof(uint32_t) * 2);
            buffer_agregar_uint32(paquete->buffer, pid);
            buffer_agregar_uint32(paquete->buffer, registros->pc);
            enviar_paquete(paquete, socket_dispatch);

            eliminar_paquete(interrupcion);
            return;
        }
    }
}