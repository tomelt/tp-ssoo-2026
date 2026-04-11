#ifndef PAQUETES_H_
#define PAQUETES_H_


#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<unistd.h>
#include<netdb.h>
#include<commons/log.h>
#include<string.h>
#include<assert.h>
#include <utils/paquetes/buffer/buffer.h>
#include <utils/paquetes/serializar/serializar.h>
typedef enum {
    //HANDSHAKES
    
    KS_HANDSHAKE,
    KM_HANDSHAKE,
    CPU_HANDSHAKE,
    MS_HANDSHAKE,
    SWAP_HANDSHAKE,
    IO_HANDSHAKE


} t_opcode;

typedef struct {
    t_opcode opcode;
    t_buffer* buffer;
} t_paquete;


t_paquete* crear_paquete(t_opcode);
void enviar_paquete(t_paquete*, int);
void eliminar_paquete(t_paquete*);
void adherir_buffer(t_paquete* paquete, unsigned int size);


#endif