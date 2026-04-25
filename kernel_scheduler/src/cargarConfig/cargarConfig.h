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
    char** queuesAlgorithms; //es un array
    int rrQuantum;
    char* queuePreemption;
    int suspensionTimeout;
    char* puertoScheduler;
    char* ipMemoria;
    char* puertoMemoria;

} configValor;

configValor *copiarConfig(t_config*);

#endif