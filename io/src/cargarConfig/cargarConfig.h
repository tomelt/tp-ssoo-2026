#ifndef CARGARCONFIG_CARGARCONFIG_H_
#define CARGARCONFIG_CARGARCONFIG_H_

#include <stdlib.h>
#include <stdio.h>
#include<commons/log.h>
#include<commons/config.h>

typedef struct 
{
    t_log_level log_level;
    char* ipScheduler;
    char* puertoScheduler;

} configValor;

extern t_config* ioConfig;
extern configValor valoresIo;

t_log_level logLevel();
char* ipScheduler();
char* puertoScheduler();
void cargarConfig();

#endif
