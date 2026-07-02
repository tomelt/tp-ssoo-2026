#ifndef SWAP_H
#define SWAP_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <cargarConfig/cargarConfig.h>

extern FILE* archivoSwap;
extern uint32_t cantidadBloques;

void inicializar_swap();
void destruir_swap();
bool escribir_bloque(uint32_t, void*);
bool leer_bloque(uint32_t, void*);

#endif