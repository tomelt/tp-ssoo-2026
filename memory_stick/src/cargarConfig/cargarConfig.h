#ifndef CARGARCONFIG_CARGARCONFIG_H_
#define CARGARCONFIG_CARGARCONFIG_H_

#include <stdlib.h>
#include <stdio.h>
#include<commons/log.h>
#include<commons/config.h>


typedef struct 
{
    t_log_level log_level;
    int memoryDelay;
    char* ipMemoria;
    char* puertoMemoria;
    char* puertoStick;
    char* ipPropia;

} configValor;

extern t_config* stickConfig;
extern configValor valoresStick;

t_log_level logLevel();
int memoryDelay();
char* ipMemoria();
char* ipPropia();
char* puertoMemoria();
char* puertoStick();
void copiarConfig();

#endif