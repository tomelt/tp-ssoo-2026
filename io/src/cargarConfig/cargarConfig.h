#ifndef CARGARCONFIG_CARGARCONFIG_H_
#define CARGARCONFIG_CARGARCONFIG_H_

#include <stdlib.h>
#include <stdio.h>
#include <commons/config.h>
#include <commons/log.h>
#include <commons/string.h>
#include <utils/config_utils/config_utils.h>

typedef struct 
{
    t_log_level log_level;
    char* ipScheduler;
    char* puertoScheduler;
    char* identificador;
    int longitud_ident;
} configValor;

configValor *cargarConfig(t_config*, char*);

#endif
