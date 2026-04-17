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
    char* planificationAlgorithm;
    char* queuesAlgorithms;
    char* rrQuantum;
    char* queuePreemption;
    char* suspensionTimeout;
    char* puertoScheduler;
    char* ipMemoria;
    char* puertoMemoria;

} configValor;

void copiarConfig(t_config*, configValor*);

#endif