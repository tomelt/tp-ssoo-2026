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
    char* swapFileSize;
    char* ipMemoria;
    char* blockSize;
    char* puertoMemoria;

} configValor;

extern t_config* swapConfig;
extern configValor valoresSwap;

t_log_level logLevel();
char* swapFilePath();
char* swapFileSize();
char* blockSize();
char* ipMemoria();
char* puertoMemoria();
void copiarConfig();

#endif
