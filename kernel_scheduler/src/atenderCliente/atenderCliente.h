#ifndef ATENDERCLIENTESCH_H_
#define ATENDERCLIENTESCH_H_

#include <commons/log.h>
#include <utils/paquetes/paquetes.h>
#include <pthread.h>
#include <utils/hilos/hilos.h>
#include "../planificacion/planificacion.h"
<<<<<<< HEAD
#include "../planif_corto_plazo/planif_corto_plazo.h"
#include "../io_kernel/io_kernel.h"
=======
#include "../io_kernel/io_kernel.h"
#include "../planif_largo_plazo/planif_largo_plazo.h"
#include "../planif_corto_plazo/planif_corto_plazo.h"
>>>>>>> 3e528cc1fdafc54c1f4aa6b74b16dfce051ffa54

void* hilo_atender_cliente(void*);
void atenderClienteScheduler(int, t_log*);

void atender_cpu(int socket, t_log* logger);
void atender_io(int socket, t_log* logger);

void paquete_cpu(t_paquete* paquete, int socket, t_log* logger); // abstrae el switch de atender cpu
void paquete_io(t_paquete* paquete, int socket, t_log* logger); // abstrae el switch de atender io

void responderIo(t_paquete* paquete,int socket, t_log* logger);

/* === CPUS === */
void responderCpuDispatch(t_paquete* paquete,int socket, t_log* logger);
void responderCpuInterrupt(t_paquete* paquete,int socket, t_log* logger);

#endif