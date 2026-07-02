#ifndef CARGARCONFIG_CARGARCONFIG_H_
#define CARGARCONFIG_CARGARCONFIG_H_

#include <stdlib.h>
#include <stdio.h>
#include<commons/log.h>
#include<commons/config.h>


typedef struct 
{
    t_log_level log_level;
    char* swapFilePath;
    int32_t swapFileSize;
    char* ipMemoria;
    int32_t blockSize;
    char* puertoMemoria;
    int memoryDelay;

} configValor;

extern t_config* swapConfig;
extern configValor valoresSwap;

t_log_level logLevel();
char* swapFilePath();
int32_t swapFileSize();
int32_t blockSize();
char* ipMemoria();
char* puertoMemoria();
void copiarConfig();

#endif
