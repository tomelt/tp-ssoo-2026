#ifndef OPERACIONES_IO_H_
#define OPERACIONES_IO_H_

#include <commons/log.h>
#include <utils/paquetes/paquetes.h>
#include <readline/readline.h>
#include <unistd.h>
#include <string.h>

void ejecutarSleep(t_paquete*, int, t_log*);
void ejecutarStdin(t_paquete*, int, t_log*);
void ejecutarStdout(t_paquete*, int, t_log*);

#endif