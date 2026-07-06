#ifndef ADMINISTRACION_H
#define ADMINISTRACION_H

#include <stdint.h>
#include <commons/collections/list.h>
#include <commons/collections/dictionary.h>
#include <commons/bitarray.h>
#include <segmentacion/segmentacion.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

typedef struct {
    int socket;
    uint32_t base;
    uint32_t limite;
} t_mem_stick;

extern t_list* sticks_conectados;
extern uint32_t tamanio_total_memoria;

extern t_bitarray* bitmap_swap;
extern void* swap_bitarray_data;
extern t_dictionary* mapa_swap;

extern int socket_swap;
extern uint32_t tamanio_bloque_swap;

extern int socket_scheduler;

void iniciar_estructuras_administracion();
void registrar_memory_stick(int socket, uint32_t tamanio);
void inicializar_bitmap_swap(uint32_t block_size, uint32_t swap_size);
bool socket_pertenece_a_memory_stick(int socket);

#endif