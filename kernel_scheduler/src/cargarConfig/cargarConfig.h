#ifndef CARGARCONFIG_CARGARCONFIG_H_
#define CARGARCONFIG_CARGARCONFIG_H_

#include <stdlib.h>
#include <stdio.h>
#include<commons/log.h>
#include<commons/config.h>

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

extern t_config* schedulerConfig;
extern configValor valoresScheduler;


char* algoritmoPlanificacion();
char** algoritmosDeColas();
int rrQuantum();
char* queuePreemption();
int suspensionTimeout();
char* puertoScheduler();
char* ipMemoria();
char* puertoMemoria();
t_log_level logLevel();
void copiarConfig();

#endif