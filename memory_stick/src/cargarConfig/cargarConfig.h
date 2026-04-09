#ifndef CARGARCONFIG_CARGARCONFIG_H_
#define CARGARCONFIG_CARGARCONFIG_H_

#include <stdlib.h>
#include <stdio.h>
#include<commons/log.h>
#include<commons/config.h>


typedef struct 
{
    t_log_level log_level;
    char* memoryDelay;
    char* ipMemoria;
    char* puertoMemoria;
    char* puertoStick;

} configValor;

extern t_config* stickConfig;
extern configValor valoresStick;

t_log_level logLevel();
char* memoryDelay();
char* ipMemoria();
char* puertoMemoria();
char* puertoStick();
void copiarConfig();

#endif