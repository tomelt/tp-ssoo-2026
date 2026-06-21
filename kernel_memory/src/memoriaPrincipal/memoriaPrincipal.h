#ifndef MEMORIA_PRINCIPAL_H
#define MEMORIA_PRINCIPAL_H

#include <stdint.h>
#include <stdbool.h>
#include <commons/collections/list.h>
#include <commons/log.h>
#include <pthread.h>
#include <contexto/contexto.h>
#include <stdlib.h>
#include <string.h>
#include <utils/paquetes/paquetes.h>
#include <cargarConfig/cargarConfig.h>

typedef struct {
    uint32_t base;
    uint32_t tamanio;
} t_hueco;

typedef struct {
    int socket;
    uint32_t base;
    uint32_t tamanio;
} t_memory_stick;

typedef enum {
    RESULTADO_SEGMENTO_OK,
    RESULTADO_SEGMENTO_ERROR,
    RESULTADO_SEGMENTO_SIN_MEMORIA,
    RESULTADO_SEGMENTO_NECESITA_COMPACTACION
} t_resultado_segmento;

void iniciar_memoria_principal(void);
void registrar_memory_stick(int, uint32_t);
t_resultado_segmento crear_segmento_memoria(uint32_t, uint32_t, uint32_t, t_log*);
bool hay_espacio_total(uint32_t);
t_hueco* buscar_hueco_best_fit(uint32_t);
t_hueco* buscar_hueco_worst_fit(uint32_t);
void ocupar_hueco(t_hueco*, uint32_t);
void liberar_hueco(uint32_t, uint32_t);
void consolidar_huecos(void);
t_memory_stick* buscar_stick_por_direccion(uint32_t);
bool leer_memoria_usuario(uint32_t, uint32_t, uint32_t, int, t_log*);
bool escribir_memoria_usuario(uint32_t, uint32_t, uint32_t, void*, t_log*);
uint32_t obtener_memoria_libre_total(void);
uint32_t bytes_disponibles_en_stick(t_memory_stick*, uint32_t);
bool existe_segmento(uint32_t, uint32_t);
void set_socket_kernel_scheduler(int);
void notificar_nueva_memoria(void);
bool es_socket_memory_stick(int);
void notificar_memoria_corrupta(void);
void solicitar_compactacion(void);
void compactar_memoria(t_log* logger);
bool leer_bytes_memoria(uint32_t direccion_fisica, uint32_t tamanio, void* destino);
bool escribir_bytes_memoria(uint32_t direccion_fisica, uint32_t tamanio, void* origen);

#endif