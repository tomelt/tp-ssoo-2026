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
    char* segmentMaxSize;
    char* allocationStrategy;
    char* instructionDelay;
    char* compactionDelay;
    char* scriptsBasePath;
    char* puertoMemoria;

} configValor;

void copiarConfig(t_config*, configValor*);

#endif