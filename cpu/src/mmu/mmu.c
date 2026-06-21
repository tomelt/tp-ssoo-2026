#include "mmu.h"

t_resultado_traduccion traducir_direccion(uint32_t dir_logica, uint32_t tamanio_acceso,
                                           t_tabla_segmentos* tabla, uint32_t tam_max_segmento,
                                           uint32_t* dir_fisica) {
    uint32_t num_segmento = dir_logica / tam_max_segmento;
    uint32_t desplazamiento = dir_logica % tam_max_segmento;

    for (int i = 0; i < list_size(tabla->segmentos); i++) {
        t_segmento* seg = list_get(tabla->segmentos, i);

        if (seg->id == num_segmento) {
            if (desplazamiento + tamanio_acceso > seg->limite) {
                return TRADUCCION_SEG_FAULT;
            }
            *dir_fisica = seg->base + desplazamiento;
            return TRADUCCION_OK;
        }
    }

    return TRADUCCION_SEG_FAULT;
}
