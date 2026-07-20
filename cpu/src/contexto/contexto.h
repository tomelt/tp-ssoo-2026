#ifndef CONTEXTO_H_
#define CONTEXTO_H_
#include <stdint.h>
#include <stdlib.h>
#include <commons/log.h>
#include <utils/paquetes/paquetes.h>
#include <cargarConfig/cargarConfig.h>
#include <mmu/mmu.h>
#include <sticks/sticks.h>

typedef struct {
    uint32_t pc;
    uint8_t  ax;
    uint8_t  bx;
    uint8_t  cx;
    uint8_t  dx;
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t si;
    uint32_t di;
} t_registros;

typedef struct {
    t_registros registros;
    t_tabla_segmentos* tabla_segmentos;
} t_contexto_cpu;

void pedir_contexto(int socket_memoria, uint32_t pid, t_contexto_cpu* contexto, t_log* logger);
void actualizar_contexto(int socket_memoria, uint32_t pid, t_registros* registros);
void destruir_contexto(t_contexto_cpu* contexto);
void destruir_contexto_parcial(t_contexto_cpu* contexto, t_log* logger); // libera solo lo interno (uso con struct en stack)
void refrescar_tabla_segmentos(int socket_memoria, uint32_t pid, t_contexto_cpu* contexto, t_log* logger);

#endif