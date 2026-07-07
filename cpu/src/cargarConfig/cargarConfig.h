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
    int32_t idCpu;
    char* ipMemoria;
    char* puertoMemoria;
    char* ipScheduler;
    char* puertoScheduler;
    char* ip_kernel_memory;
    char* puerto_kernel_memory;
    int32_t segmentMaxSize;   // NUEVO
} configValor;

configValor *copiarConfig(t_config*, char*);

#endif
