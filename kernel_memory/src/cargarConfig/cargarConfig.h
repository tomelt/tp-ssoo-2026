#ifndef CARGARCONFIG_CARGARCONFIG_H_
#define CARGARCONFIG_CARGARCONFIG_H_

#include <stdlib.h>
#include <stdio.h>
#include <commons/log.h>
#include <commons/config.h>

typedef struct 
{
    t_log_level log_level;
    int segmentMaxSize;             
    char* allocationStrategy;
    int instructionDelay;
    int compactionDelay;
    char* sctriptsBasePath;
    char* puertoMemoria;
} configValor;

extern t_config* memoriaConfig;
extern configValor valoresMemory;


int segmentMaxSize();
char* allocationStrategy();
int instructionDelay();
int compactionDelay();
char* sctriptsBasePath();
char* puertoMemoria();
t_log_level logLevel();
void copiarConfig();

#endif