#ifndef INICIAR_H_
#define INICIAR_H_

#include <commons/log.h>
#include <commons/config.h>
#include <stdlib.h>
#include <unistd.h>

t_log* iniciarLog(char* , char* , t_log_level );
t_config* iniciarConfig(char* path);
void liberarRecursos(int , t_config* , t_log* );
void liberarConexion(int );


#endif