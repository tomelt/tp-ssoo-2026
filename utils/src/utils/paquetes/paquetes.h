#ifndef PAQUETES_H
#define PAQUETES_H


#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<unistd.h>
#include<netdb.h>
#include<commons/log.h>
#include<string.h>
#include<assert.h>

typedef enum {
    //HANDSHAKES
    
    KS_HANDSHAKE,
    KM_HANDSHAKE,
    CPU_HANDSHAKE,
    MS_HANDSHAKE,
    SWAP_HANDSHAKE,
    IO_HANDSHAKE


} t_opcode;

typedef struct
{
    unsigned int size;
    unsigned int offset; 
    void* stream;
} t_buffer;

typedef struct {
    t_opcode opcode;
    t_buffer* buffer;
} t_paquete;


typedef enum {
    KERNEL_SCHEDULER,
    KERNEL_MEMORY,
    CPU,
    MEMORY_STICK,
    SWAP,
    IO,
    DESCONOCIDO //
} t_modulos;

typedef struct {
    t_modulos modulo;
    int32_t id;
} t_handshake;

t_paquete* crear_paquete(t_opcode);
void adherir_buffer(t_paquete*, unsigned int);
void agregar_a_buffer(t_buffer*, void*, unsigned int);
void leer_de_buffer(t_buffer*, void*, unsigned int);
void buffer_agregar_uint32(t_buffer*, uint32_t);
void buffer_agregar_uint8(t_buffer*, uint8_t);
void buffer_agregar_string(t_buffer*, uint32_t, char*);
uint32_t buffer_leer_uint32(t_buffer*);
uint8_t buffer_leer_uint8(t_buffer*);
char* buffer_leer_string(t_buffer*, uint32_t);
void* serializar_paquete(t_paquete*, uint32_t);
void enviar_paquete(t_paquete*, int);
void eliminar_paquete(t_paquete*);
////void deserializar_paquete(int, t_log*); ////
void eliminar_buffer(t_buffer*);


void enviar_handshake(int socket, t_opcode opcode, t_modulos modulo, int32_t id);

t_handshake recibir_handshake(int socket, t_log* logger, t_opcode* opcode_recibido);

int32_t deserializar_paquete(int socket, t_log* logger, t_opcode* opcode_out, t_handshake* handshake_out);

char* nombre_modulo(t_modulos ); // para recibir palabra y no numero

//void enviar_handshake_modulo(int socket, t_modulos modulo, int32_t id);

void enviar_handshake(int socket, t_opcode , t_modulos , int32_t );

t_handshake recibir_handshake(int , t_log* , t_opcode*); 


char* nombre_modulo(t_modulos);

#endif