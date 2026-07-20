#ifndef ATENDERCPU_H_
#define ATENDERCPU_H_
#include <commons/log.h>
#include <utils/paquetes/paquetes.h>
#include <utils/hilos/hilos.h>
#include <stdint.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>

extern void* memoria;
extern uint32_t tamanio_memoria;
extern int memory_delay;

void* hilo_atender_cliente(void* arg);
void atenderCliente(int socket, t_log* logger);
#endif