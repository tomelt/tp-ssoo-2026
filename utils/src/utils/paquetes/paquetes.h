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

typedef enum {
    //HANDSHAKES
    KS_HANDSHAKE,
    KM_HANDSHAKE,
    CPU_HANDSHAKE,
    MS_HANDSHAKE,
    SWAP_HANDSHAKE,
    IO_HANDSHAKE,
    CPU_DISPATCH_HANDSHAKE,
    CPU_INTERRUPT_HANDSHAKE,
    //KERNEL_MEMORY
    INSTRUCCION,
    CREAR_PROCESO,
    PEDIR_INSTRUCCION,
    PEDIR_ESPACIO_LIBRE,
    LEER_MEMORIA,
    ESCRIBIR_MEMORIA,
    //CPU -> MEMORY
    PEDIR_CONTEXTO,
    ACTUALIZAR_CONTEXTO,

    //SCHEDULER -> CPU
    INTERRUPCION_FIN_QUANTUM, //
    DISPATCH_PROCESO,
    //CPU -> SCHEDULER
    FIN_PROCESO,
    CPU_FIN_QUANTUM, //
    //IO
    IO_SLEEP,
    IO_STDIN,
    IO_STDOUT,
    IO_FIN
} t_opcode;
typedef struct
{
  uint32_t size;
  uint32_t offset;
  void* stream;
} t_buffer;

typedef struct {
    t_opcode opcode;
    t_buffer* buffer;
} t_paquete;

/* FUNCIONES DE PAQUETES */
t_paquete* crear_paquete(t_opcode);
void enviar_paquete(t_paquete*, int);
void eliminar_paquete(t_paquete*);

/* FUNCIONES DE BUFFER */
void adherir_buffer(t_paquete* , unsigned int);
void agregar_a_buffer(t_buffer*, void*, unsigned int);
void eliminar_buffer(t_buffer*);

/* FUNCIONES DE AGREGAR BUFFER */
void buffer_agregar_uint32(t_buffer*, uint32_t);
void buffer_agregar_uint8(t_buffer*, uint8_t);
void buffer_agregar_string(t_buffer*, uint32_t, char*);

/* FUNCIONES DE LEER BUFFER*/
void leer_de_buffer(t_buffer*, void*, unsigned int);
uint32_t buffer_leer_uint32(t_buffer*);
uint8_t buffer_leer_uint8(t_buffer*);
char* buffer_leer_string(t_buffer*, uint32_t);

/* FUNCIONES DE SERIALIZAR*/
void* serializar_paquete(t_paquete* , int );
t_paquete* recibir_paquete(int );

#endif