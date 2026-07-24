#ifndef SEGMENTACION_H
#define SEGMENTACION_H

#include <commons/collections/list.h>
#include <contexto/contexto.h>
#include <administracion/administracion.h>
#include <cargarConfig/cargarConfig.h>
#include <ioFisica/ioFisica.h>
#include <commons/log.h>
#include <unistd.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

typedef struct {
    uint32_t base;
    uint32_t limite;
} t_hueco;

extern t_list* huecos_libres;
extern pthread_mutex_t mutex_huecos;

void iniciar_segmentacion();
void agregar_hueco_libre(uint32_t, uint32_t);
void consolidar_huecos();
uint32_t espacio_libre_total();
void ejecutar_compactacion(t_log*);
bool asignar_hueco(uint32_t, uint32_t*);

#endif