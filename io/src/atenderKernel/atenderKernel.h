#ifndef ATENDERKERNEL_H_
#define ATENDERKERNEL_H_
#include <commons/log.h>
#include <utils/paquetes/paquetes.h>

void atenderKernel(int socket, t_log* logger);

void atender_sleep(int socket, t_log* logger, t_paquete* paquete);
void atender_stdin(int socket, t_log* logger, t_paquete* paquete);
void atender_stdout(int socket, t_log* logger, t_paquete* paquete);
#endif