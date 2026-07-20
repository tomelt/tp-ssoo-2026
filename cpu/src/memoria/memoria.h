#ifndef MEMORIA_H_
#define MEMORIA_H_
#include <stdint.h>
#include <utils/paquetes/paquetes.h>
#include <commons/log.h>
#include <cargarConfig/cargarConfig.h>
#include <sticks/sticks.h>

char* pedir_instruccion(int socket_memoria, uint32_t pid, uint32_t pc, t_log* logger);
#endif