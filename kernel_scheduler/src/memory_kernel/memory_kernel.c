#include "memory_kernel.h"
#include "../planificacion/planificacion.h"
#include "../planif_largo_plazo/planif_largo_plazo.h"
#include "../planif_mediano_plazo/planif_mediano_plazo.h"
extern int socket_memoria;
pthread_mutex_t mutex_memoria = PTHREAD_MUTEX_INITIALIZER;

static bool pendiente_nueva_memoria = false;
static bool pendiente_memoria_corrupta = false;

static bool es_notificacion_memory(t_opcode opcode)
{
    return opcode == NUEVA_MEMORIA_DISPONIBLE || opcode == MEMORIA_CORRUPTA;
}

static void marcar_notificacion_memory(t_opcode opcode)
{
    switch (opcode) {
        case NUEVA_MEMORIA_DISPONIBLE:
            log_info(loggerScheduler, "Kernel Memory notificó NUEVA_MEMORIA_DISPONIBLE");
            pendiente_nueva_memoria = true;
            break;

        case MEMORIA_CORRUPTA:
            log_error(loggerScheduler, "Kernel Memory notificó MEMORIA_CORRUPTA");
            pendiente_memoria_corrupta = true;
            break;

        default:
            break;
    }
}

static t_paquete* recibir_respuesta_memory(t_opcode esperado)
{
    while (1) {
        t_paquete* respuesta = recibir_paquete(socket_memoria);

        if (respuesta == NULL) {
            log_error(loggerScheduler, "Kernel Memory se desconectó");
            return NULL;
        }

        if (respuesta->opcode == esperado) {
            return respuesta;
        }

        if (es_notificacion_memory(respuesta->opcode)) {
            marcar_notificacion_memory(respuesta->opcode);
            continue;
        }

        return respuesta;
    }
}

static void procesar_notificaciones_memory_pendientes(void)
{
    if (pendiente_memoria_corrupta) {
        pendiente_memoria_corrupta = false;
        finalizar_todos_los_procesos_por_bsod();
        return;
    }

    if (pendiente_nueva_memoria) {
        pendiente_nueva_memoria = false;
        intentar_desuspender_procesos();
    }
}

static bool manejar_compactacion_completa(void)
{
    pthread_mutex_lock(&mutex_compactacion);
    compactacion_en_progreso = true;
    pthread_mutex_unlock(&mutex_compactacion);

    log_info(loggerScheduler, "## Inicio de compactación");

    int cantidad_cpus_a_desalojar = enviar_interrupcion_a_cpus_por_compactacion();

    for (int i = 0; i < cantidad_cpus_a_desalojar; i++) {
        sem_wait(&sem_desalojo_compactacion);
    }

    t_paquete* paquete = crear_paquete(CPUS_DESALOJADAS);
    adherir_buffer(paquete, 0);
    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = recibir_respuesta_memory(COMPACTACION_FINALIZADA);

    bool ok = respuesta != NULL && respuesta->opcode == COMPACTACION_FINALIZADA;

    if (!ok) {
        log_error(loggerScheduler, "Kernel Memory no confirmó COMPACTACION_FINALIZADA");
    }

    pthread_mutex_lock(&mutex_compactacion);
    compactacion_en_progreso = false;
    pthread_mutex_unlock(&mutex_compactacion);

    if (ok) {
        log_info(loggerScheduler, "## Fin de compactación");
    }

    sem_post(&sem_cpu_disponible);
    sem_post(&sem_procesos_en_ready);

    return ok;
}


void enviar_crear_proceso_a_memory(int socket_memoria, t_proceso* proceso){
    pthread_mutex_lock(&mutex_memoria);

    t_paquete* paquete = crear_paquete(CREAR_PROCESO);
    uint32_t longitud_path = strlen(proceso->path_instrucciones) + 1;

    adherir_buffer(paquete, sizeof(uint32_t) + sizeof(uint32_t) + longitud_path);
    buffer_agregar_uint32(paquete->buffer, proceso->pcb.pid);
    buffer_agregar_string(paquete->buffer, proceso->path_instrucciones);

    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = recibir_respuesta_memory(PROCESO_CREADO_OK);

    if (respuesta == NULL || respuesta->opcode != PROCESO_CREADO_OK) {
        log_error(loggerScheduler, "Kernel Memory no confirmó CREAR_PROCESO para PID %d", proceso->pcb.pid);
    }

    pthread_mutex_unlock(&mutex_memoria);
    procesar_notificaciones_memory_pendientes();
}

char* pedir_lectura_memory(uint32_t pid, uint32_t direccion_logica, uint32_t tamanio)
{
    pthread_mutex_lock(&mutex_memoria);
    t_paquete* paquete = crear_paquete(LEER_MEMORIA_LOGICA);
   
    adherir_buffer(paquete, sizeof(uint32_t) * 3);
    buffer_agregar_uint32(paquete->buffer, pid);
    buffer_agregar_uint32(paquete->buffer, direccion_logica);
    buffer_agregar_uint32(paquete->buffer, tamanio);

    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = recibir_respuesta_memory(LECTURA_OK);

    if (respuesta == NULL) {
        pthread_mutex_unlock(&mutex_memoria);
        log_error(loggerScheduler, "kernel memory se desconectó al LEER_MEMORIA_LOGICA");
        procesar_notificaciones_memory_pendientes();
        return NULL;
    }

    if (respuesta->opcode != LECTURA_OK) {
        log_error(loggerScheduler, "Kernel Memory respondió error en LEER_MEMORIA_LOGICA. Opcode: %d", respuesta->opcode);
        pthread_mutex_unlock(&mutex_memoria);
        procesar_notificaciones_memory_pendientes();
        return NULL;
    }

    char* contenido = malloc(tamanio);
    leer_de_buffer(respuesta->buffer, contenido, tamanio);

    pthread_mutex_unlock(&mutex_memoria);

    procesar_notificaciones_memory_pendientes();

    return contenido;
}

bool pedir_escritura_memory(uint32_t pid, uint32_t direccion_logica, uint32_t tamanio, void* datos)
{
    pthread_mutex_lock(&mutex_memoria);

    t_paquete* paquete = crear_paquete(ESCRIBIR_MEMORIA_LOGICA);
    // PID + direccion logica + tamaño + bytes a escribir
    adherir_buffer(paquete, sizeof(uint32_t) * 3 + tamanio);
    buffer_agregar_uint32(paquete->buffer, pid);
    buffer_agregar_uint32(paquete->buffer, direccion_logica);
    buffer_agregar_uint32(paquete->buffer, tamanio);
    agregar_a_buffer(paquete->buffer, datos, tamanio);

    enviar_paquete(paquete, socket_memoria);

    // memory debe confirmar el pedido
    t_paquete* respuesta = recibir_respuesta_memory(ESCRITURA_OK);
    if (respuesta == NULL) {
        pthread_mutex_unlock(&mutex_memoria);
        log_error(loggerScheduler, "Kernel Memory se desconectó durante ESCRIBIR_MEMORIA_LOGICA");
        procesar_notificaciones_memory_pendientes();
        return false;
    }

    bool ok = respuesta->opcode == ESCRITURA_OK;

    if (!ok) {
        log_error(loggerScheduler, "Respuesta inválida de Kernel Memory para ESCRIBIR_MEMORIA");
    }

    pthread_mutex_unlock(&mutex_memoria);
    procesar_notificaciones_memory_pendientes();
    return ok;
}

void pedir_fin_proceso_a_memory(uint32_t pid) {

    pthread_mutex_lock(&mutex_memoria);

    t_paquete* paquete = crear_paquete(FINALIZAR_PROCESO); 
    
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, pid);
    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = recibir_respuesta_memory(PROCESO_FINALIZADO_OK);

    bool ok = respuesta != NULL && respuesta->opcode == PROCESO_FINALIZADO_OK;

    if (!ok) {
        log_error(loggerScheduler, "Kernel Memory no confirmó FINALIZAR_PROCESO para PID %d", pid);
    }

    if (respuesta != NULL) {
        eliminar_paquete(respuesta);
    }

    pthread_mutex_unlock(&mutex_memoria);

    procesar_notificaciones_memory_pendientes();

    if (ok) {
        intentar_desuspender_procesos();
    }
}

bool enviar_crear_segmento_a_memory(uint32_t pid, uint32_t id_segmento, uint32_t tamanio)
{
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
        procesar_notificaciones_memory_pendientes();
        return false;
    }

    bool ok = false;

    switch (respuesta->opcode) {
        case SEGMENTO_CREADO_OK:
            ok = true;
            break;

        case SEGMENTO_SIN_MEMORIA:
            log_warning(loggerScheduler, "PID %d - Kernel Memory respondió SEGMENTO_SIN_MEMORIA", pid);
            ok = false;
            break;

        case SEGMENTO_NECESITA_COMPACTACION:
            log_warning(
                loggerScheduler,
                "PID %d - Kernel Memory respondió SEGMENTO_NECESITA_COMPACTACION",
                pid
            );

            if (manejar_compactacion_completa()) {
                pthread_mutex_unlock(&mutex_memoria);

                procesar_notificaciones_memory_pendientes();
                intentar_desuspender_procesos();

                return enviar_crear_segmento_a_memory(pid, id_segmento, tamanio);
            }

            ok = false;
            break;

        case SEGMENTO_ERROR:
            log_error(loggerScheduler, "PID %d - Kernel Memory respondió SEGMENTO_ERROR", pid);
            ok = false;
            break;

        case NUEVA_MEMORIA_DISPONIBLE:
        case MEMORIA_CORRUPTA:
            marcar_notificacion_memory(respuesta->opcode);
            ok = false;
            break;

        default:
            log_error(
                loggerScheduler,
                "Respuesta inesperada de Kernel Memory al crear segmento. Opcode: %d",
                respuesta->opcode
            );
            ok = false;
            break;
    }

    pthread_mutex_unlock(&mutex_memoria);

    procesar_notificaciones_memory_pendientes();

    return ok;
}

bool enviar_eliminar_segmento_a_memory(uint32_t pid, uint32_t id_segmento) {
    pthread_mutex_lock(&mutex_memoria);

    t_paquete* paquete = crear_paquete(ELIMINAR_SEGMENTO);

    adherir_buffer(paquete, sizeof(uint32_t) * 2);
    buffer_agregar_uint32(paquete->buffer, pid);
    buffer_agregar_uint32(paquete->buffer, id_segmento);

    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = recibir_respuesta_memory(SEGMENTO_ELIMINADO_OK);

    if (respuesta == NULL) {
        log_error(loggerScheduler, "Kernel Memory se desconectó durante ELIMINAR_SEGMENTO");
        pthread_mutex_unlock(&mutex_memoria);
        procesar_notificaciones_memory_pendientes();
        return false;
    }

    bool ok = respuesta->opcode == SEGMENTO_ELIMINADO_OK;

    if (!ok) {
        log_error(
            loggerScheduler,
            "Kernel Memory no confirmó ELIMINAR_SEGMENTO para PID %d - Segmento %d. Opcode: %d",
            pid,
            id_segmento,
            respuesta->opcode
        );
    }

    pthread_mutex_unlock(&mutex_memoria);

    procesar_notificaciones_memory_pendientes();

    if (ok) {
        intentar_desuspender_procesos();
    }

    return ok;
}

bool pedir_suspension_a_memory(t_proceso* proceso)
{
    pthread_mutex_lock(&mutex_memoria);

    t_paquete* paquete = crear_paquete(SUSPENDER_PROCESO);

    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, proceso->pcb.pid);

    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = recibir_respuesta_memory(PROCESO_SUSPENDIDO_OK);

    if (respuesta == NULL) {
        pthread_mutex_unlock(&mutex_memoria);
        log_error(loggerScheduler, "Kernel Memory se desconectó durante SUSPENDER_PROCESO");
        procesar_notificaciones_memory_pendientes();
        return false;
    }

    bool ok = respuesta->opcode == PROCESO_SUSPENDIDO_OK;

    if (!ok) {
        log_error(loggerScheduler, "Kernel Memory no pudo suspender PID %d", proceso->pcb.pid);
    }

    pthread_mutex_unlock(&mutex_memoria);

    procesar_notificaciones_memory_pendientes();

    if (ok) {
        intentar_desuspender_procesos();
    }

    return ok;
}

bool pedir_desuspension_a_memory(t_proceso* proceso)
{
    pthread_mutex_lock(&mutex_memoria);

    t_paquete* paquete = crear_paquete(DES_SUSPENDER_PROCESO);
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, proceso->pcb.pid);

    enviar_paquete(paquete, socket_memoria);

    t_paquete* respuesta = recibir_paquete(socket_memoria);
    if (respuesta == NULL) {
        pthread_mutex_unlock(&mutex_memoria);
        log_error(loggerScheduler, "Kernel Memory se desconectó durante DES_SUSPENDER_PROCESO");
        procesar_notificaciones_memory_pendientes();
        return false;
    }

    bool ok = false;

    switch (respuesta->opcode) {
        case PROCESO_DES_SUSPENDIDO_OK:
            ok = true;
            break;

        case ERROR_DES_SUSPENSION_COMPACTAR:
            log_warning(
                loggerScheduler,
                "Kernel Memory no pudo desuspender PID %d porque requiere compactación",
                proceso->pcb.pid
            );
            ok = false;
            break;

        case NUEVA_MEMORIA_DISPONIBLE:
        case MEMORIA_CORRUPTA:
            marcar_notificacion_memory(respuesta->opcode);
            ok = false;
            break;

        default:
            log_error(
                loggerScheduler,
                "Respuesta inesperada de Kernel Memory al desuspender PID %d. Opcode: %d",
                proceso->pcb.pid,
                respuesta->opcode
            );
            ok = false;
            break;
    }

    pthread_mutex_unlock(&mutex_memoria);
    procesar_notificaciones_memory_pendientes();
    return ok;
}