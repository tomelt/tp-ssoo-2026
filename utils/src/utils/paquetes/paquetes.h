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
<<<<<<< HEAD
  //HANDSHAKES
  KS_HANDSHAKE,
  KM_HANDSHAKE,
  CPU_HANDSHAKE,
  MS_HANDSHAKE,
  SWAP_HANDSHAKE,
  IO_HANDSHAKE,

  //KERNEL_MEMORY
  PEDIR_INSTRUCCION,
  RESPUESTA_INSTRUCCION,

  PEDIR_CONTEXTO,
  RESPUESTA_CONTEXTO,

  ACTUALIZAR_CONTEXTO,

  PEDIR_ESPACIO_LIBRE,
  RESPUESTA_ESPACIO_LIBRE,

  LEER_MEMORIA,
  LECTURA_OK,

  ESCRIBIR_MEMORIA,
  ESCRITURA_OK,

  CREAR_PROCESO,
  PROCESO_CREADO_OK
=======
    //HANDSHAKES
    KS_HANDSHAKE,
    KM_HANDSHAKE,

    CPU_DISPATCH_HANDSHAKE,
    CPU_INTERRUPT_HANDSHAKE,
    
    MS_HANDSHAKE,
    SWAP_HANDSHAKE,
    IO_HANDSHAKE,

    //KERNEL_MEMORY
    INSTRUCCION,
    CREAR_PROCESO,
    PEDIR_INSTRUCCION,
    PEDIR_ESPACIO_LIBRE,
    LEER_MEMORIA,
    ESCRIBIR_MEMORIA,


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
    IO_FIN,

    SLEEP_OP,
    SLEEP_IO,
    STDIN_OP,
    STDOUT_OP,

    /*IO cuando termina el sleep manda un paquete con opcode IO_FIN al Kernel 
    y el Kernel cuando le manda el pedido usa SLEEP_IO con PID y tiempo.
    
    IO se conecta    →  IO  manda IO_SLEEP   →  Kernel registra que es una IO de tipo SLEEP

    Proceso ejecuta SLEEP 3000:
    CPU              →  CPU manda SLEEP_OP   →  Kernel recibe, bloquea proceso
    Kernel           →  manda SLEEP_IO       →  IO ejecuta usleep(3000ms)
    IO termina       →  IO  manda IO_FIN     →  Kernel desbloquea proceso → READY*/

    //MUTEX
    MUTEX_CREATE_OP,
    MUTEX_LOCK_OP,
    MUTEX_UNLOCK_OP,
    MUTEX_OK,
    MUTEX_BLOQUEADO,

    OK
>>>>>>> kernelScheduler
    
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
void buffer_agregar_string(t_buffer*, char*);

/* FUNCIONES DE LEER BUFFER*/
void leer_de_buffer(t_buffer*, void*, unsigned int);
uint32_t buffer_leer_uint32(t_buffer*);
uint8_t buffer_leer_uint8(t_buffer*);
char* buffer_leer_string(t_buffer*, uint32_t);

/* FUNCIONES DE SERIALIZAR*/
void* serializar_paquete(t_paquete* , int );
t_paquete* recibir_paquete(int );

#endif