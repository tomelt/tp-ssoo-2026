#ifndef ATENDERCLIENTESCH_H_
#define ATENDERCLIENTESCH_H_

#include <commons/log.h>
#include <utils/paquetes/paquetes.h>
#include <pthread.h>
#include <utils/hilos/hilos.h>

void* hilo_atender_cliente(void*);
void atenderClienteScheduler(int, t_log*);

#endif