#ifndef SERIALIZAR_H_
#define SERIALIZAR_H_

#include <utils/paquetes/paquetes.h>

void* serializar_paquete(t_paquete* , int );
t_paquete* recibir_paquete(int );

#endif