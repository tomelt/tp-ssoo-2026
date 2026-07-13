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
#include <utils/sockets/sockets.h>
#include <pthread.h>

typedef struct {
    int socket;
    uint32_t base;
    uint32_t limite;
    char* ip;
    char* puerto;
    int socket_datos;               // NUEVO: conexión KM→stick para rw_fisica
    pthread_mutex_t mutex_datos;    // NUEVO: serializa send+recv sobre socket_datos
} t_mem_stick;

extern t_list* sticks_conectados;
extern uint32_t tamanio_total_memoria;

extern t_bitarray* bitmap_swap;
extern void* swap_bitarray_data;
extern t_dictionary* mapa_swap;

extern int socket_swap;
extern uint32_t tamanio_bloque_swap;

extern int socket_scheduler;

extern t_list* cpus_conectadas;


void iniciar_estructuras_administracion();
void registrar_memory_stick(int socket, uint32_t tamanio);
void inicializar_bitmap_swap(uint32_t block_size, uint32_t swap_size);
bool socket_pertenece_a_memory_stick(int socket);
void guardar_info_stick(int socket, char* ip, char* puerto);
void registrar_cpu(int socket);
void avisar_stick_a_cpus(t_mem_stick* stick);
void enviar_sticks_existentes_a_cpu(int socket_cpu);
t_mem_stick* buscar_stick_por_socket(int socket);

#endif