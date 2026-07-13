#ifndef INTERRUPCIONES_H_
#define INTERRUPCIONES_H_

#include <stdbool.h>
#include <commons/log.h>
#include <utils/paquetes/paquetes.h>

// Lanza el hilo que escucha interrupciones del Kernel Scheduler (recv bloqueante, sin espera activa)
void iniciar_interrupciones(int socket_interrupt, t_log* logger);

// Si había una interrupción pendiente: la consume, deja su tipo en *tipo_out y devuelve true.
// Si no había, devuelve false y no toca *tipo_out.
bool consumir_interrupcion(t_opcode* tipo_out);

// Descarta cualquier interrupción pendiente (usar al recibir un dispatch nuevo:
// una interrupción pendiente en ese momento es siempre del proceso anterior)
void limpiar_interrupcion(void);

#endif