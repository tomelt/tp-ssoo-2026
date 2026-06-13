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

void ejecutar_proceso(uint32_t pid, t_registros* registros, int socket_memoria, int socket_dispatch, int socket_interrupt, t_log* logger)
{
    while (1) {
        char* instruccion_str = pedir_instruccion(socket_memoria, pid, registros->pc, logger);
        t_instruccion* instr = decodificar(instruccion_str);
        free(instruccion_str);

        log_info(logger, "## PID: %u - Ejecutando: %s - %s %s %s",
                 pid, instr->nombre,
                 instr->arg1 ? instr->arg1 : "",
                 instr->arg2 ? instr->arg2 : "",
                 instr->arg3 ? instr->arg3 : "");

        t_resultado_execute resultado = ejecutar_instruccion(instr, registros, pid, logger);

        if (resultado == ES_SYSCALL) {
            registros->pc++;
            actualizar_contexto(socket_memoria, pid, registros);
            enviar_syscall(instr, registros, pid, socket_dispatch, logger);
            destruir_instruccion(instr);
            return;
        }

        if (resultado == SIGUIENTE_NORMAL) {
            registros->pc++;
        }
        // SIGUIENTE_SALTO: el PC ya fue actualizado por la instruccion (SET PC / JNZ)

        destruir_instruccion(instr);

        if (hay_interrupcion(socket_interrupt)) {
            t_paquete* interrupcion = recibir_paquete(socket_interrupt);
            log_info(logger, "## Interrupción recibida");

            actualizar_contexto(socket_memoria, pid, registros);

            t_paquete* paquete = crear_paquete(CPU_FIN_QUANTUM);
            adherir_buffer(paquete, sizeof(uint32_t) * 2);
            buffer_agregar_uint32(paquete->buffer, pid);
            buffer_agregar_uint32(paquete->buffer, registros->pc);
            enviar_paquete(paquete, socket_dispatch);

            eliminar_paquete(interrupcion);
            return;
        }
    }
}