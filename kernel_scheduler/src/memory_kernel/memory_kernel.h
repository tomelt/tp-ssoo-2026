#ifndef MEMORY_KERNEL_H_
#define MEMORY_KERNEL_H_

#include "../planificacion/planificacion.h"
#include "../planif_largo_plazo/planif_largo_plazo.h"
#include "../planif_corto_plazo/planif_corto_plazo.h"
#include "../planif_mediano_plazo/planif_mediano_plazo.h"
#include <utils/paquetes/paquetes.h>
#include <string.h>
#include <stdbool.h>

bool enviar_crear_proceso_a_memory(int socket_memoria, t_proceso* proceso);
char* pedir_lectura_memory(uint32_t pid, uint32_t direccion_logica, uint32_t tamanio);
bool pedir_escritura_memory(uint32_t pid, uint32_t direccion_logica, uint32_t tamanio, void* datos);
void pedir_fin_proceso_a_memory(uint32_t pid);
bool enviar_crear_segmento_a_memory(t_cpu* cpu_solicitante, uint32_t pid, uint32_t id_segmento, uint32_t tamanio);
bool enviar_eliminar_segmento_a_memory(uint32_t pid, uint32_t id_segmento);
bool pedir_suspension_a_memory(t_proceso* proceso);
bool pedir_desuspension_a_memory(t_proceso* proceso);
void* escuchar_notificaciones_memory(void* arg);

#endif
