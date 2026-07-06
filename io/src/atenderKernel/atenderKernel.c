#include "atenderKernel.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void atenderKernel(int socket, t_log* logger)
{
    while (1) {
        t_paquete* paquete = recibir_paquete(socket);

        if (paquete == NULL) {
            log_warning(logger, "Se desconectó Kernel Scheduler");
            return;
        }

        switch (paquete->opcode) {
            case IO_SLEEP:
                atender_sleep(socket, logger, paquete);
                break;

            case IO_STDIN:
                atender_stdin(socket, logger, paquete);
                break;

            case IO_STDOUT:
                atender_stdout(socket, logger, paquete);
                break;

            default:
                log_warning(logger, "Opcode desconocido: %d", paquete->opcode);
                break;
        }

        eliminar_paquete(paquete);
    }
}

void atender_sleep(int socket, t_log* logger, t_paquete* paquete)
{
    uint32_t pid = buffer_leer_uint32(paquete->buffer);
    uint32_t tiempo_ms = buffer_leer_uint32(paquete->buffer);

    log_info(logger, "## PID: %u - Inicio de IO", pid);
    log_info(logger, "## PID: %u - Haciendo sleep por %u milisegundos.", pid, tiempo_ms);

    usleep(tiempo_ms * 1000);

    log_info(logger, "## PID: %u - Fin de IO", pid);

    t_paquete* fin = crear_paquete(IO_FIN);
    adherir_buffer(fin, 0);
    enviar_paquete(fin, socket);
}

void atender_stdin(int socket, t_log* logger, t_paquete* paquete)
{
    uint32_t pid = buffer_leer_uint32(paquete->buffer);
    uint32_t tamanio = buffer_leer_uint32(paquete->buffer);

    log_info(logger, "## PID: %u - Inicio de IO", pid);
    log_info(logger, "## PID: %u - Ingrese %u caracteres:", pid, tamanio);

    char* buffer_leido = malloc(tamanio);
    memset(buffer_leido, '\0', tamanio);

    char* linea = malloc(tamanio + 2);
    if (fgets(linea, tamanio + 2, stdin) != NULL) {
        size_t leidos = strlen(linea);
        if (leidos > 0 && linea[leidos - 1] == '\n') {
            linea[--leidos] = '\0';
        }
        uint32_t a_copiar = (uint32_t)leidos < tamanio ? (uint32_t)leidos : tamanio;
        memcpy(buffer_leido, linea, a_copiar);
    }
    free(linea);

    log_info(logger, "## PID: %u - Fin de IO", pid);

    // tamanio_datos + datos crudos (no por strlen, porque puede haber '\0' de relleno)
    t_paquete* fin = crear_paquete(IO_FIN);
    adherir_buffer(fin, sizeof(uint32_t) + tamanio);
    buffer_agregar_uint32(fin->buffer, tamanio);
    agregar_a_buffer(fin->buffer, buffer_leido, tamanio);
    enviar_paquete(fin, socket);

    free(buffer_leido);
}

void atender_stdout(int socket, t_log* logger, t_paquete* paquete)
{
    uint32_t pid = buffer_leer_uint32(paquete->buffer);
    uint32_t tamanio = buffer_leer_uint32(paquete->buffer);

    char* contenido = malloc(tamanio + 1);
    leer_de_buffer(paquete->buffer, contenido, tamanio);
    contenido[tamanio] = '\0';

    log_info(logger, "## PID: %u - Inicio de IO", pid);
    log_info(logger, "## PID: %u - %s", pid, contenido);
    log_info(logger, "## PID: %u - Fin de IO", pid);

    free(contenido);

    t_paquete* fin = crear_paquete(IO_FIN);
    adherir_buffer(fin, 0);
    enviar_paquete(fin, socket);
}