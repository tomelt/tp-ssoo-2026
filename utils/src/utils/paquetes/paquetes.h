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
    PEDIR_INSTRUCCION,
    RESPUESTA_INSTRUCCION,
    PEDIR_CONTEXTO,
    RESPUESTA_CONTEXTO,
    ACTUALIZAR_CONTEXTO,
    PEDIR_ESPACIO_LIBRE,
    RESPUESTA_ESPACIO_LIBRE,
    LEER_MEMORIA,
    LECTURA_OK,
    LECTURA_ERROR,
    ESCRIBIR_MEMORIA,
    ESCRITURA_OK,
    ESCRITURA_ERROR,
    CREAR_PROCESO,
    PROCESO_CREADO_OK,
    FINALIZAR_PROCESO,
    PROCESO_FINALIZADO_OK,
    SUSPENDER_PROCESO,
    PROCESO_SUSPENDIDO_OK,
    PROCESO_SUSPENDIDO_ERROR,
    DESUSPENDER_PROCESO,
    PROCESO_DESUSPENDIDO_OK,
    PROCESO_DESUSPENDIDO_ERROR,
    INSTRUCCION,
    FINALIZAR_PROCESO,
    PROCESO_FINALIZADO_OK,

    CREAR_SEGMENTO,
    SEGMENTO_CREADO_OK,
    SEGMENTO_ERROR,
    SEGMENTO_SIN_MEMORIA,
    SEGMENTO_NECESITA_COMPACTACION,

    ELIMINAR_SEGMENTO,
    SEGMENTO_ELIMINADO_OK,

    LECTURA_ERROR,
    ESCRITURA_ERROR,

    NUEVA_MEMORIA_DISPONIBLE,
    MEMORIA_CORRUPTA,

    INICIAR_COMPACTACION,
    CPUS_DESALOJADAS,
    COMPACTACION_FINALIZADA,

    LEER_STICK,
    LECTURA_STICK_OK,
    ESCRIBIR_STICK,
    ESCRITURA_STICK_OK,

    //SEGMENTOS
    CREAR_SEGMENTO,
    SEGMENTO_CREADO_OK,
    SEGMENTO_SIN_MEMORIA,
    SEGMENTO_NECESITA_COMPACTACION,
    SEGMENTO_ERROR,
    ELIMINAR_SEGMENTO,
    SEGMENTO_ELIMINADO_OK,

    //COMPACTACION
    INICIAR_COMPACTACION,
    COMPACTACION_FINALIZADA,
    CPUS_DESALOJADAS,

    //SCHEDULER -> CPU
    INTERRUPCION_FIN_QUANTUM,
    DISPATCH_PROCESO,
    INTERRUPCION_PRIORIDAD,

    // Memory -> Scheduler
    MEMORIA_CORRUPTA, // BSOD
    NUEVA_MEMORIA_DISPONIBLE,

    //CPU -> SCHEDULER
    FIN_PROCESO,
    CPU_FIN_QUANTUM,
    CPU_DESALOJO_PRIORIDAD,
    SEG_FAULT_OP,
    INIT_PROC_OP,

    //IO
    IO_SLEEP,
    IO_STDIN,
    IO_STDOUT,
    IO_FIN,
    SLEEP_OP,
    SLEEP_IO,
    STDIN_OP,
    STDOUT_OP,

    //MUTEX
    MUTEX_CREATE_OP,
    MEM_ALLOC_OP,
    MEM_FREE_OP,
    MEM_ALLOC_OK,
    MEM_ALLOC_ERROR,
    MUTEX_LOCK_OP,
    MUTEX_UNLOCK_OP,
    MUTEX_OK,
    MUTEX_BLOQUEADO,

/*
    //MEMORY STICK
    ESCRIBIR_STICK,
    ESCRITURA_STICK_OK,
    LEER_STICK,
    LECTURA_STICK_OK,
*/

    //SWAP
    SUSPENDER_PROCESO,
    PROCESO_SUSPENDIDO_OK,
    DES_SUSPENDER_PROCESO,
    PROCESO_DES_SUSPENDIDO_OK,
    ERROR_DES_SUSPENSION_COMPACTAR,

    OK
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