#include "administracion.h"

t_list* sticks_conectados;
t_list* cpus_conectadas;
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
    cpus_conectadas = list_create();  
}

void registrar_memory_stick(int socket, uint32_t tamanio) {
    t_mem_stick* nuevo_stick = malloc(sizeof(t_mem_stick));
    nuevo_stick->socket = socket;

    nuevo_stick->ip = NULL;
    nuevo_stick->puerto = NULL;
    nuevo_stick->socket_datos = -1;
    pthread_mutex_init(&nuevo_stick->mutex_datos, NULL);

    t_hueco* h = malloc(sizeof(t_hueco));  

    pthread_mutex_lock(&mutex_huecos);
    nuevo_stick->base = tamanio_total_memoria;
    nuevo_stick->limite = tamanio_total_memoria + tamanio;
    tamanio_total_memoria += tamanio;

    h->base = nuevo_stick->base;
    h->limite = nuevo_stick->limite;
    list_add(huecos_libres, h);
    consolidar_huecos();
    pthread_mutex_unlock(&mutex_huecos);

    list_add(sticks_conectados, nuevo_stick);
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

void guardar_info_stick(int socket, char* ip, char* puerto) {
    for (int i = 0; i < list_size(sticks_conectados); i++) {
        t_mem_stick* stick = list_get(sticks_conectados, i);
        if (stick->socket == socket) {
            stick->ip = strdup(ip);
            stick->puerto = strdup(puerto);
            stick->socket_datos = iniciar_cliente(ip, puerto);   // NUEVO
            return;
        }
    }
}

void registrar_cpu(int socket) {
    int* socket_guardado = malloc(sizeof(int));
    *socket_guardado = socket;
    list_add(cpus_conectadas, socket_guardado);
}

static void enviar_stick_a_cpu(int socket_cpu, t_mem_stick* stick) {
    if (stick->ip == NULL || stick->puerto == NULL) {
        return;
    }
    t_paquete* paquete = crear_paquete(NUEVO_STICK_PARA_CPU);
    uint32_t longitud_ip = strlen(stick->ip) + 1;
    uint32_t longitud_puerto = strlen(stick->puerto) + 1;
    adherir_buffer(paquete, sizeof(uint32_t) + longitud_ip
                          + sizeof(uint32_t) + longitud_puerto
                          + sizeof(uint32_t)
                          + sizeof(uint32_t));
    buffer_agregar_string(paquete->buffer, stick->ip);
    buffer_agregar_string(paquete->buffer, stick->puerto);
    buffer_agregar_uint32(paquete->buffer, stick->base);
    buffer_agregar_uint32(paquete->buffer, stick->limite);
    enviar_paquete(paquete, socket_cpu);
}

void avisar_stick_a_cpus(t_mem_stick* stick) {
    for (int i = 0; i < list_size(cpus_conectadas); i++) {
        int* socket_cpu = list_get(cpus_conectadas, i);
        enviar_stick_a_cpu(*socket_cpu, stick);
    }
}

void enviar_sticks_existentes_a_cpu(int socket_cpu) {
    uint32_t cantidad = 0;
    for (int i = 0; i < list_size(sticks_conectados); i++) {
        t_mem_stick* stick = list_get(sticks_conectados, i);
        if (stick->ip != NULL && stick->puerto != NULL) {
            cantidad++;
        }
    }

    t_paquete* paquete_cantidad = crear_paquete(LISTA_STICKS);
    adherir_buffer(paquete_cantidad, sizeof(uint32_t));
    buffer_agregar_uint32(paquete_cantidad->buffer, cantidad);
    enviar_paquete(paquete_cantidad, socket_cpu);

    for (int i = 0; i < list_size(sticks_conectados); i++) {
        t_mem_stick* stick = list_get(sticks_conectados, i);
        enviar_stick_a_cpu(socket_cpu, stick);
    }
}

t_mem_stick* buscar_stick_por_socket(int socket) {
    for (int i = 0; i < list_size(sticks_conectados); i++) {
        t_mem_stick* stick = list_get(sticks_conectados, i);
        if (stick->socket == socket) {
            return stick;
        }
    }
    return NULL;
}