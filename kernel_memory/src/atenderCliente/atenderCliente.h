#ifndef ATENDER_CLIENTE_H
#define ATENDER_CLIENTE_H

#include <commons/log.h>
#include <utils/paquetes/paquetes.h>
#include <utils/hilos/hilos.h>
#include <handlersMemoria/handlersMemoria.h>
#include <ioFisica/ioFisica.h>
#include <administracion/administracion.h>
#include <stdlib.h>
#include <unistd.h>

void* hilo_atender_cliente(void*);
void atenderClienteMemoria(int, t_log*);

#endif