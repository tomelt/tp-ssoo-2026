#ifndef MMU_H_
#define MMU_H_
#include <stdint.h>
#include <commons/collections/list.h>

typedef struct {
    uint32_t id;
    uint32_t base;
    uint32_t limite;
} t_segmento;

typedef struct {
    t_list* segmentos; // de t_segmento*
} t_tabla_segmentos;

typedef enum {
    TRADUCCION_OK,
    TRADUCCION_SEG_FAULT
} t_resultado_traduccion;

t_resultado_traduccion traducir_direccion(uint32_t dir_logica, uint32_t tamanio_acceso,
                                           t_tabla_segmentos* tabla, uint32_t tam_max_segmento,
                                           uint32_t* dir_fisica);
#endif