#ifndef SOCKET_H_
#define SOCKET_H_

#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<unistd.h>
#include<netdb.h>
#include<commons/log.h>
#include<commons/collections/list.h>
#include<string.h>
#include<assert.h>

int iniciar_cliente(char*, char*);
int iniciar_server(char*);
int esperar_cliente(t_log*, char*, int);
void handshake_cliente(int, t_log*);
void handshake_server(int, t_log*);

#endif
