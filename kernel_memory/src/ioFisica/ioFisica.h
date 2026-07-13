#ifndef IO_FISICA_H
#define IO_FISICA_H

#include <administracion/administracion.h>
#include <utils/paquetes/paquetes.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <commons/log.h>
#include <pthread.h>

bool rw_fisica(uint32_t, uint32_t, void*, bool, t_log*);
void disparar_bsod(t_log*);

#endif