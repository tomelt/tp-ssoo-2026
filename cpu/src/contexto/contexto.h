#ifndef CONTEXTO_H_
#define CONTEXTO_H_
#include <stdint.h>
#include <stdlib.h>
#include <commons/log.h>
#include <utils/paquetes/paquetes.h>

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

void pedir_contexto(int socket_memoria, uint32_t pid, t_registros* registros);
void actualizar_contexto(int socket_memoria, uint32_t pid, t_registros* registros);
#endif