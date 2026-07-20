#include "memoria.h"

extern configValor valoresCpu;

char* pedir_instruccion(int socket_memoria, uint32_t pid, uint32_t pc, t_log* logger)
{
    t_paquete* paquete = crear_paquete(PEDIR_INSTRUCCION);
    adherir_buffer(paquete, sizeof(uint32_t) * 2);
    buffer_agregar_uint32(paquete->buffer, pid);
    buffer_agregar_uint32(paquete->buffer, pc);
    enviar_paquete(paquete, socket_memoria);

    log_info(logger, "## PID: %u - FETCH - Program Counter: %u", pid, pc);

    t_paquete* respuesta = esperar_respuesta_memoria(socket_memoria, valoresCpu.idCpu, logger);
    if (respuesta == NULL) {
        perror("Se perdio la conexion con Kernel Memory al pedir instruccion");
        exit(EXIT_FAILURE);
    }

    uint32_t longitud = buffer_leer_uint32(respuesta->buffer);
    char* instruccion = buffer_leer_string(respuesta->buffer, longitud);
    eliminar_paquete(respuesta);

    return instruccion;
}