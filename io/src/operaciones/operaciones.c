#include "operaciones.h"

void ejecutarSleep(t_paquete* paquete, int socket_scheduler, t_log* logger){
    uint32_t pid = buffer_leer_uint32(paquete->buffer);
    uint32_t tiempo = buffer_leer_uint32(paquete->buffer);

    log_info(logger, "## PID: %u - Inicio de IO", pid);
    log_info(logger, "## PID: %u - Haciendo sleep por %u milisegundos.", pid, tiempo);

    usleep(tiempo * 1000);

    log_info(logger, "## PID: %u - Fin de IO", pid);

    t_paquete* respuesta = crear_paquete(IO_FIN);
    adherir_buffer(respuesta, sizeof(uint32_t));
    buffer_agregar_uint32(respuesta->buffer, pid);
    enviar_paquete(respuesta, socket_scheduler);
}


void ejecutarStdin(t_paquete* paquete, int socket_scheduler, t_log* logger){
    uint32_t pid = buffer_leer_uint32(paquete->buffer);
    uint32_t cantidadCaracteres = buffer_leer_uint32(paquete->buffer);

    log_info(logger, "## PID: %u - Inicio de IO", pid);
    log_info(logger, "## PID: %u - Ingrese %u caracteres:", pid, cantidadCaracteres);

    char* entrada = readline(">");
    char* datos = calloc(1, cantidadCaracteres);

    if (entrada != NULL) {
        uint32_t largo = strlen(entrada);
        if (largo > cantidadCaracteres) {
            memcpy(datos, entrada, cantidadCaracteres);
        } else {
            memcpy(datos, entrada, largo);
        }
        free(entrada);
    }

    log_info(logger, "## PID: %u - Fin de IO", pid);

    t_paquete* respuesta = crear_paquete(IO_FIN);
    adherir_buffer(respuesta, sizeof(uint32_t) + cantidadCaracteres);
    buffer_agregar_uint32(respuesta->buffer, cantidadCaracteres);  // era pid, ahora cantidadCaracteres
    agregar_a_buffer(respuesta->buffer, datos, cantidadCaracteres);
    enviar_paquete(respuesta, socket_scheduler);

    free(datos);
}


void ejecutarStdout(t_paquete* paquete, int socket_scheduler, t_log* logger){
    uint32_t pid = buffer_leer_uint32(paquete->buffer);
    uint32_t tamanio = buffer_leer_uint32(paquete->buffer);
    char* contenido = buffer_leer_string(paquete->buffer, tamanio);

    log_info(logger, "## PID: %u - Inicio de IO", pid);
    log_info(logger, "## PID: %u - %.*s", pid, tamanio, contenido);
    log_info(logger, "## PID: %u - Fin de IO", pid);

    free(contenido);

    t_paquete* respuesta = crear_paquete(IO_FIN);
    adherir_buffer(respuesta, sizeof(uint32_t));
    buffer_agregar_uint32(respuesta->buffer, pid);
    enviar_paquete(respuesta, socket_scheduler);

}