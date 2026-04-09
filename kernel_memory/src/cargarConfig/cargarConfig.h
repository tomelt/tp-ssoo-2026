#ifndef CARGARCONFIG_CARGARCONFIG_H_
#define CARGARCONFIG_CARGARCONFIG_H_

#include <stdlib.h>
#include <stdio.h>
#include<commons/log.h>
#include<commons/config.h>

typedef struct 
{
    t_log_level log_level;
    char* segmentMaxSize;
    char* allocationStrategy;
    char* instructionDelay;
    char* compactionDelay;
    char* sctriptsBasePath;
    char* puertoMemoria;

} configValor;

extern t_config* memoriaConfig;
extern configValor valoresMemory;


t_log_level logLevel();
char* segmentMaxSize();
char* allocationStrategy();
char* instructionDelay();
char* compactionDelay();
char* sctriptsBasePath();
char* puertoMemoria();
void copiarConfig();

#endif