#ifndef CICLO_H_
#define CICLO_H_

#include <commons/log.h>
#include <utils/paquetes/paquetes.h>
#include <registros/registros.h>
#include <ciclos/decode/decode.h>
#include <ciclos/execute/execute.h>
#include <poll.h>

char* fetch(uint32_t pid, uint32_t pc, int socket_memoria, t_log* logger);
void ejecutar_ciclo(uint32_t pid, t_registros* registros, int socket_memoria, int socket_dispatch, int socket_interrupt, t_log* logger);
bool check_interrupt(int socket_interrupt, t_log* logger);
void enviar_fin_proceso(int socket_dispatch, uint32_t pid, uint32_t pc);
void enviar_fin_quantum(int socket_dispatch, uint32_t pid, uint32_t pc);
void pedir_contexto(uint32_t pid, t_registros* registros, int socket_memoria, t_log* logger);
void devolver_contexto(uint32_t pid, t_registros* registros, int socket_memoria, t_log* logger);

#endif
