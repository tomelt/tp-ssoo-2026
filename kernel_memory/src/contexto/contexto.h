#ifndef CONTEXTO_H
#define CONTEXTO_H

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <commons/collections/list.h>
#include <commons/string.h>
#include <commons/collections/dictionary.h>
#include <segmentacion/segmentacion.h>
#include <pthread.h>


typedef struct {
    uint32_t pc;        // Program Counter, indica la próxima instrucción a ejecuta 
    uint8_t ax;         // Registro Numérico de propósito general 
    uint8_t bx;         // Lo mismo...
    uint8_t cx;         
    uint8_t dx;         
    uint32_t eax;       
    uint32_t ebx;        
    uint32_t ecx;       
    uint32_t edx;       
    uint32_t si;        // Contiene la dirección lógica de memoria de origen
    uint32_t di;        // Contiene la dirección lógica de memoria de destino
} t_registros_cpu;

typedef struct {
    uint32_t id;
    uint32_t base;
    uint32_t limite;
} t_segmento;

typedef struct {
    t_list* segmentos;   
} t_tabla_segmentos;

typedef struct {
    uint32_t pid;
    t_registros_cpu registros;
    t_tabla_segmentos* tabla_segmentos;
} t_contexto_ejecucion;

extern pthread_mutex_t mutex_contextos;

void iniciar_contextos();
void crear_contexto(uint32_t);
t_contexto_ejecucion* obtener_contexto(uint32_t);
void actualizar_contexto(t_contexto_ejecucion*);
void eliminar_contexto(uint32_t);
void destruir_contextos();
void liberar_segmentos_de_proceso(uint32_t);
t_list* obtener_todos_los_contextos(void);

#endif