#ifndef HILOS_H_
#define HILOS_H_

#include <commons/log.h>
#include <utils/paquetes/paquetes.h>

typedef struct{
    int socketCliente;
    t_log* logger;
} argsCliente;

argsCliente* paqueteHilo(t_log*, int);
void confirmarHandshake(int);

#endif
