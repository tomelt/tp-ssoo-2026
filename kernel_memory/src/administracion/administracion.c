#include "administracion.h"

t_list* sticks_conectados;
uint32_t tamanio_total_memoria = 0;

t_bitarray* bitmap_swap = NULL;
void* swap_bitarray_data = NULL;
t_dictionary* mapa_swap;

int socket_swap = -1;
uint32_t tamanio_bloque_swap = 0;

int socket_scheduler = -1;

void iniciar_estructuras_administracion() {
    sticks_conectados = list_create();
    mapa_swap = dictionary_create(); 
}

void registrar_memory_stick(int socket, uint32_t tamanio) {
    t_mem_stick* nuevo_stick = malloc(sizeof(t_mem_stick));
    nuevo_stick->socket = socket;
    
    nuevo_stick->base = tamanio_total_memoria;
    nuevo_stick->limite = tamanio_total_memoria + tamanio;
    
    list_add(sticks_conectados, nuevo_stick);
    tamanio_total_memoria += tamanio;

    agregar_hueco_libre(nuevo_stick->base, nuevo_stick->limite);
}

void inicializar_bitmap_swap(uint32_t block_size, uint32_t swap_size) {
    if (bitmap_swap != NULL) return; 
    
    uint32_t cantidad_bloques = swap_size / block_size;
    
    size_t bytes_bitarray = (size_t) ceil((double)cantidad_bloques / 8.0);
    
    swap_bitarray_data = malloc(bytes_bitarray);
    
    memset(swap_bitarray_data, 0, bytes_bitarray); 
    
    bitmap_swap = bitarray_create_with_mode(swap_bitarray_data, bytes_bitarray, LSB_FIRST);
}

bool socket_pertenece_a_memory_stick(int socket)
{
    if (sticks_conectados == NULL) {
        return false;
    }

    for (int i = 0; i < list_size(sticks_conectados); i++) {
        t_mem_stick* stick = list_get(sticks_conectados, i);

        if (stick != NULL && stick->socket == socket) {
            return true;
        }
    }

    return false;
}