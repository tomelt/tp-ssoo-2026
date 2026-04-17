#ifndef CARGARCONFIG_CARGARCONFIG_H_
#define CARGARCONFIG_CARGARCONFIG_H_

#include <stdlib.h>
#include <stdio.h>
#include <commons/log.h>
#include <commons/config.h>
#include <utils/config_utils/config_utils.h>

typedef struct 
{
    t_log_level log_level;
    int memoryDelay;
    char* ipMemoria;
    char* puertoMemoria;
    char* puertoStick;

} configValor;

void copiarConfig(t_config*, configValor*);

#endif