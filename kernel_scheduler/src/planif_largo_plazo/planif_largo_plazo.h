#ifndef PLANIF_LARGO_PLAZO_H_
#define PLANIF_LARGO_PLAZO_H_
#include "../planificacion/planificacion.h"
#include "../memory_kernel/memory_kernel.h"
#include <cargarConfig/cargarConfig.h>

/*Se encargará de ingresar Procesos de NEW -> READY. Dado que los Procesos
 inician sin memoria asignada, este pasaje se podrá realizar sin ninguna limitación. 
*/

extern int socket_memoria;

void iniciar_planif_largo_plazo();
void* hilo_fn_largo_plazo(void* arg);

void encolar_en_new(t_proceso* proceso);
void mover_a_ready(t_proceso* proceso);  // solo mueve a ready (me sirve para desalojo que no quiero crear un proceso solo moverlo)
void mover_new_a_ready(t_proceso *proceso);// le dice al memory que cree el proceso y mueve a ready
t_proceso *sacar_de_new();
void mover_a_exit(t_proceso* proceso);


void mover_a_exit_con_motivo(t_proceso* proceso, char* motivo); // permite EXIT con motivo BSOD
void finalizar_todos_los_procesos_por_bsod(); // BSOD por corrupcion de memoria

#endif