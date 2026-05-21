#ifndef IO_KERNEL_H_
#define IO_KERNEL_H_

#include "../planificacion/planificacion.h"
#include "../planif_largo_plazo/planif_largo_plazo.h"
#include "../planif_corto_plazo/planif_corto_plazo.h"
typedef struct {
    t_proceso* proceso;   
    char* tipo_io;     
    uint32_t tiempo_ms;         
    uint32_t direccion_logica;   
    uint32_t tamanio;            
} t_pedido_io;


t_io* buscar_io_por_tipo(char* tipo_io);
<<<<<<< HEAD
void bloquear_proceso_por_io(t_proceso* proceso);
void finalizar_io(t_io* io, t_paquete* paquete);

void enviar_o_encolar_io(t_io* io, t_proceso* proceso);

void enviar_sleep_a_io(t_io* io, uint32_t pid, uint32_t tiempo_ms);
void enviar_stdin_a_io(t_io* io, uint32_t pid, uint32_t tamanio);
void enviar_stdout_a_io(t_io* io, uint32_t pid, char* contenido);
=======
void bloquear_proceso_por_io(t_proceso* proceso, t_cpu* cpu, char* tipo_io);
void finalizar_io(char* tipo_io);
void enviar_sleep_a_io(t_io* io, uint32_t pid, uint32_t tiempo_ms);
>>>>>>> origin/KernelScheduler-MutexyBlock

#endif