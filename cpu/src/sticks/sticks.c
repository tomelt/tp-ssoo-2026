#include "sticks.h"
#include <utils/paquetes/paquetes.h>
#include <utils/sockets/sockets.h>
#include <handshake/handshake.h>
#include <stdlib.h>
#include <string.h>

t_list* sticks_locales;

void iniciar_sticks_locales() {
    sticks_locales = list_create();
}

void agregar_stick_local(char* ip, char* puerto, uint32_t base, uint32_t limite, uint32_t id_cpu, t_log* logger) {
    t_stick_cpu* stick = malloc(sizeof(t_stick_cpu));
    stick->ip = strdup(ip);
    stick->puerto = strdup(puerto);
    stick->base = base;
    stick->limite = limite;

    // Nos conectamos al stick
    stick->socket = iniciar_cliente(ip, puerto);
    mandarHandshakeCPU(stick->socket, CPU_HANDSHAKE, id_cpu);
    resultadoHandshake(stick->socket, "MEMORY STICK", logger);

    list_add(sticks_locales, stick);
    log_info(logger, "## Conectado a Memory Stick en %s:%s [base=%u, limite=%u]",
             ip, puerto, base, limite);
}

void recibir_lista_sticks(int socket_memoria, uint32_t id_cpu, t_log* logger) {
    // KM manda primero un paquete LISTA_STICKS con la cantidad
    t_paquete* paquete_cantidad = recibir_paquete(socket_memoria);
    if (paquete_cantidad == NULL || paquete_cantidad->opcode != LISTA_STICKS) {
        log_error(logger, "No llegó LISTA_STICKS de Kernel Memory");
        if (paquete_cantidad != NULL) eliminar_paquete(paquete_cantidad);
        return;
    }
    uint32_t cantidad = buffer_leer_uint32(paquete_cantidad->buffer);
    eliminar_paquete(paquete_cantidad);

    // Después, esa cantidad de paquetes NUEVO_STICK_PARA_CPU
    for (uint32_t i = 0; i < cantidad; i++) {
        t_paquete* paquete = recibir_paquete(socket_memoria);
        if (paquete == NULL || paquete->opcode != NUEVO_STICK_PARA_CPU) {
            log_error(logger, "No llegó NUEVO_STICK_PARA_CPU esperado");
            if (paquete != NULL) eliminar_paquete(paquete);
            return;
        }

        uint32_t longitud_ip = buffer_leer_uint32(paquete->buffer);
        char* ip = buffer_leer_string(paquete->buffer, longitud_ip);
        uint32_t longitud_puerto = buffer_leer_uint32(paquete->buffer);
        char* puerto = buffer_leer_string(paquete->buffer, longitud_puerto);
        uint32_t base = buffer_leer_uint32(paquete->buffer);
        uint32_t limite = buffer_leer_uint32(paquete->buffer);

        agregar_stick_local(ip, puerto, base, limite, id_cpu, logger);

        free(ip);
        free(puerto);
        eliminar_paquete(paquete);
    }
}

t_stick_cpu* buscar_stick_por_direccion(uint32_t dir_fisica) {
    for (int i = 0; i < list_size(sticks_locales); i++) {
        t_stick_cpu* stick = list_get(sticks_locales, i);
        if (dir_fisica >= stick->base && dir_fisica < stick->limite) {
            return stick;
        }
    }
    return NULL;
}

t_paquete* esperar_respuesta_memoria(int socket_memoria, uint32_t id_cpu, t_log* logger) {
    while (1) {
        t_paquete* paquete = recibir_paquete(socket_memoria);
        
        if (paquete == NULL) {
            log_error(logger, "Se perdió la conexión con Kernel Memory");
            exit(EXIT_FAILURE);
        }

        if (paquete->opcode == NUEVO_STICK_PARA_CPU) {
            log_info(logger, "Se agregó un Memory Stick en tiempo de ejecución");
            
            uint32_t longitud_ip = buffer_leer_uint32(paquete->buffer);
            char* ip = buffer_leer_string(paquete->buffer, longitud_ip);
            uint32_t longitud_puerto = buffer_leer_uint32(paquete->buffer);
            char* puerto = buffer_leer_string(paquete->buffer, longitud_puerto);
            uint32_t base = buffer_leer_uint32(paquete->buffer);
            uint32_t limite = buffer_leer_uint32(paquete->buffer);

            agregar_stick_local(ip, puerto, base, limite, id_cpu, logger);

            free(ip);
            free(puerto);
            eliminar_paquete(paquete);
            
            continue; 
        } 
        else {
            return paquete;
        }
    }
}