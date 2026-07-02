#ifndef HANDLERS_H
#define HANDLERS_H

#include <commons/log.h>
#include <utils/paquetes/paquetes.h>
#include <swap/swap.h>

void handle_leer_stick(int socket_cliente, t_buffer* buffer, t_log* logger);

void handle_escribir_stick(int socket_cliente, t_buffer* buffer, t_log* logger);

#endif