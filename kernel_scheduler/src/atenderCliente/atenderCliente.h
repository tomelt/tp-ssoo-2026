#ifndef ATENDERCLIENTESCH_H_
#define ATENDERCLIENTESCH_H_
#include <commons/log.h>
#include <utils/paquetes/paquetes.h>
#include <pthread.h>
#include <utils/hilos/hilos.h>
#include "../planificacion/planificacion.h"
#include "../io_kernel/io_kernel.h"
#include "../planif_largo_plazo/planif_largo_plazo.h"
#include "../planif_corto_plazo/planif_corto_plazo.h"

void* hilo_atender_cliente(void*);
void atenderClienteScheduler(int, t_log*);

void paquete_cpu(t_paquete* paquete, int socket, t_log* logger);
void paquete_io(t_paquete* paquete, int socket, t_log* logger);

/* === HANDSHAKES === */
void responderCpuDispatch(t_paquete* paquete, int socket, t_log* logger);
void responderCpuInterrupt(t_paquete* paquete, int socket, t_log* logger);
void responderIo(t_paquete* paquete, int socket, t_log* logger);

#endif