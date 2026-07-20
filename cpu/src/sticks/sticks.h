#ifndef STICKS_H_
#define STICKS_H_

#include <../../utils/src/utils/paquetes/paquetes.h>
#include <stdint.h>
#include <commons/collections/list.h>
#include <commons/log.h>

typedef struct {
    char* ip;
    char* puerto;
    uint32_t base;
    uint32_t limite;
    int socket;
} t_stick_cpu;

extern t_list* sticks_locales;

void iniciar_sticks_locales();
void recibir_lista_sticks(int socket_memoria, uint32_t id_cpu, t_log* logger);
void agregar_stick_local(char* ip, char* puerto, uint32_t base, uint32_t limite, uint32_t id_cpu, t_log* logger);
t_stick_cpu* buscar_stick_por_direccion(uint32_t dir_fisica);
t_paquete* esperar_respuesta_memoria(int socket_memoria, uint32_t id_cpu, t_log* logger);

#endif