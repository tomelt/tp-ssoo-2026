#ifndef ATENDERCLIENTE_H_
#define ATENDERCLIENTE_H_

#include <commons/log.h>
#include <utils/paquetes/paquetes.h>

//Tal vez podrian ser variables globales?
typedef struct{
    int socketCliente;
    t_log* logger;
} argsCliente;

void atenderClienteMemoria(int, t_log* );
void responderCpu(t_paquete* , int , t_log* );
void responderMemstick(t_paquete* , int , t_log* );
void responderSwap(t_log* , uint32_t , uint32_t );
void responderKernelSCH(t_log* , int);
void confirmarHandshake(int );
argsCliente* paqueteHilo(t_log*, int);

#endif