#ifndef ATENDERCLIENTEKM_H_
#define ATENDERCLIENTEKM_H_

#include <commons/log.h>
#include <utils/paquetes/paquetes.h>
#include <utils/hilos/hilos.h>
#include <handlersMemoria/handlersMemoria.h>
#include <instrucciones/instrucciones.h>
#include <contexto/contexto.h>
#include <memoria/memoria.h>

void atenderClienteMemoria(int, t_log* );
void responderCpu(t_paquete* , int , t_log* );
void responderMemstick(t_paquete* , int , t_log* );
void responderSwap(t_paquete*, t_log*);
void responderKernelSCH(t_log* , int);
void* hilo_atender_cliente(void*);
void actuar_segun_opcode(int, t_paquete*, t_log*);

#endif