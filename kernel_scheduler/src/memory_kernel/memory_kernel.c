#include "memory_kernel.h"

void enviar_crear_proceso_a_memory(int socket_memoria, t_proceso* proceso){
    //Kernel Memory recibe PID y path de instrucciones
    
    uint32_t longitud_path = strlen(proceso->path_instrucciones) + 1;
    t_paquete* paquete = crear_paquete(CREAR_PROCESO);    
    adherir_buffer(paquete,   
                   sizeof(uint32_t)              // PID
                 + sizeof(uint32_t)              // longitud del string 
                 + longitud_path);               // path

    buffer_agregar_uint32(paquete->buffer, proceso->pcb.pid);
    buffer_agregar_string(paquete->buffer, longitud_path, proceso->path_instrucciones);

    enviar_paquete(paquete, socket_memoria); // enviar paquete ya libera paquete

} 
