#include "memory_kernel.h"
#include "../planificacion/planificacion.h"
extern int socket_memoria;
pthread_mutex_t mutex_memoria = PTHREAD_MUTEX_INITIALIZER;


void enviar_crear_proceso_a_memory(int socket_memoria, t_proceso* proceso){
    pthread_mutex_lock(&mutex_memoria);

    uint32_t longitud_path = strlen(proceso->path_instrucciones) + 1;
    t_paquete* paquete = crear_paquete(CREAR_PROCESO);
    adherir_buffer(paquete, sizeof(uint32_t) + sizeof(uint32_t) + longitud_path);
    buffer_agregar_uint32(paquete->buffer, proceso->pcb.pid);
    buffer_agregar_string(paquete->buffer, proceso->path_instrucciones);
    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = recibir_paquete(socket_memoria);
    if (respuesta != NULL) {
        eliminar_paquete(respuesta);
    }

    pthread_mutex_unlock(&mutex_memoria);
}

char* pedir_lectura_memory(uint32_t pid, uint32_t direccion_logica, uint32_t tamanio)
{
    pthread_mutex_lock(&mutex_memoria);
    t_paquete* paquete = crear_paquete(LEER_MEMORIA);
    // PID + direccion logica + tamaño.
    adherir_buffer(paquete, sizeof(uint32_t) * 3);
    buffer_agregar_uint32(paquete->buffer, pid);
    buffer_agregar_uint32(paquete->buffer, direccion_logica);
    buffer_agregar_uint32(paquete->buffer, tamanio);
    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = recibir_paquete(socket_memoria);

    if (respuesta == NULL) {
        pthread_mutex_unlock(&mutex_memoria);
        log_error(loggerScheduler, "kernel memory se desconectó al LEER_MEMORIA");
        return NULL;
    }

    char* contenido = malloc(tamanio);

    // memory debe devolver tamanio bytes
    leer_de_buffer(respuesta->buffer, contenido, tamanio);

    eliminar_paquete(respuesta);
    pthread_mutex_unlock(&mutex_memoria);

    return contenido;
}

bool pedir_escritura_memory(uint32_t pid, uint32_t direccion_logica, uint32_t tamanio, void* datos)
{
    pthread_mutex_lock(&mutex_memoria);

    t_paquete* paquete = crear_paquete(ESCRIBIR_MEMORIA);
    // PID + direccion logica + tamaño + bytes a escribir
    adherir_buffer(paquete, sizeof(uint32_t) * 3 + tamanio);
    buffer_agregar_uint32(paquete->buffer, pid);
    buffer_agregar_uint32(paquete->buffer, direccion_logica);
    buffer_agregar_uint32(paquete->buffer, tamanio);
    agregar_a_buffer(paquete->buffer, datos, tamanio);
    enviar_paquete(paquete, socket_memoria);

    // memory debe confirmar el pedido
    t_paquete* respuesta = recibir_paquete(socket_memoria);
    if (respuesta == NULL) {
        pthread_mutex_unlock(&mutex_memoria);
        log_error(loggerScheduler, "Kernel Memory se desconectó durante ESCRIBIR_MEMORIA");
        return false;
    }

    bool ok = respuesta->opcode == ESCRITURA_OK;
    if (!ok) {
        log_error(loggerScheduler, "Respuesta inválida de Kernel Memory para ESCRIBIR_MEMORIA");
    }
    eliminar_paquete(respuesta);
    pthread_mutex_unlock(&mutex_memoria);
    return ok;
}

void pedir_fin_proceso_a_memory(uint32_t pid) {

    pthread_mutex_lock(&mutex_memoria);
    t_paquete* paquete = crear_paquete(FINALIZAR_PROCESO); 
    
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, pid);
    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = recibir_paquete(socket_memoria);
    if (respuesta != NULL) eliminar_paquete(respuesta);

    pthread_mutex_unlock(&mutex_memoria);
}

bool enviar_crear_segmento_a_memory(uint32_t pid, uint32_t id_segmento, uint32_t tamanio) {
    pthread_mutex_lock(&mutex_memoria);

    t_paquete* paquete = crear_paquete(CREAR_SEGMENTO);
    adherir_buffer(paquete, sizeof(uint32_t) * 3);
    buffer_agregar_uint32(paquete->buffer, pid);
    buffer_agregar_uint32(paquete->buffer, id_segmento);
    buffer_agregar_uint32(paquete->buffer, tamanio);
    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = recibir_paquete(socket_memoria);
    if (respuesta == NULL) {
        log_error(loggerScheduler, "Kernel Memory se desconectó durante CREAR_SEGMENTO");
        pthread_mutex_unlock(&mutex_memoria);
        return false;
    }

    bool ok = respuesta->opcode == SEGMENTO_CREADO_OK;
    eliminar_paquete(respuesta);
    pthread_mutex_unlock(&mutex_memoria);
    return ok;
}

bool enviar_eliminar_segmento_a_memory(uint32_t pid, uint32_t id_segmento) {
    pthread_mutex_lock(&mutex_memoria);

    t_paquete* paquete = crear_paquete(ELIMINAR_SEGMENTO);
    adherir_buffer(paquete, sizeof(uint32_t) * 2);
    buffer_agregar_uint32(paquete->buffer, pid);
    buffer_agregar_uint32(paquete->buffer, id_segmento);
    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = recibir_paquete(socket_memoria);
    if (respuesta == NULL) {
        log_error(loggerScheduler, "Kernel Memory se desconectó durante ELIMINAR_SEGMENTO");
        pthread_mutex_unlock(&mutex_memoria);
        return false;
    }

    bool ok = respuesta->opcode == SEGMENTO_ELIMINADO_OK;
    eliminar_paquete(respuesta);
    pthread_mutex_unlock(&mutex_memoria);
    return ok;
}

bool pedir_suspension_a_memory(t_proceso* proceso)
{
    pthread_mutex_lock(&mutex_memoria);

    t_paquete* paquete = crear_paquete(SUSPENDER_PROCESO);
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, proceso->pcb.pid);

    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = recibir_paquete(socket_memoria);
    if (respuesta == NULL) {
        pthread_mutex_unlock(&mutex_memoria);
        log_error(loggerScheduler, "Kernel Memory se desconectó durante SUSPENDER_PROCESO");
        return false;
    }

    bool ok = respuesta->opcode == PROCESO_SUSPENDIDO_OK;

    if (!ok) {
        log_error(loggerScheduler, "Kernel Memory no pudo suspender PID %d", proceso->pcb.pid);
    }

    eliminar_paquete(respuesta);
    pthread_mutex_unlock(&mutex_memoria);

    return ok;
}

bool pedir_desuspension_a_memory(t_proceso* proceso)
{
    pthread_mutex_lock(&mutex_memoria);

    t_paquete* paquete = crear_paquete(DESUSPENDER_PROCESO);
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, proceso->pcb.pid);

    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = recibir_paquete(socket_memoria);
    if (respuesta == NULL) {
        pthread_mutex_unlock(&mutex_memoria);
        log_error(loggerScheduler, "Kernel Memory se desconectó durante DESUSPENDER_PROCESO");
        return false;
    }

    bool ok = respuesta->opcode == PROCESO_DESUSPENDIDO_OK;

    if (!ok) {
        log_error(loggerScheduler, "Kernel Memory no pudo desuspender PID %d", proceso->pcb.pid);
    }

    eliminar_paquete(respuesta);
    pthread_mutex_unlock(&mutex_memoria);

    return ok;
}