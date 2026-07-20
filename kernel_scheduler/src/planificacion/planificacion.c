#include "planificacion.h"

#include <string.h> // para strdup
#include "../planif_largo_plazo/planif_largo_plazo.h"
#include "../cargarConfig/cargarConfig.h"
#include <planif_corto_plazo/planif_corto_plazo.h>
#include "../planif_mediano_plazo/planif_mediano_plazo.h"
#include <unistd.h>

t_io* io_sleep;
t_io* io_stdin;
t_io* io_stdout;

// contiene una lista de colas READY, una por prioridad, NO PROCESOS
t_list* colas_ready_cmn = NULL; 

t_monitor_queue* monitor_new = NULL;
t_monitor_list* monitor_ready = NULL;
t_monitor_list* monitor_bloq = NULL;
t_monitor_list* monitor_susp_ready = NULL;
t_monitor_list* monitor_susp_block = NULL;
t_monitor_list* monitor_exit = NULL;
t_monitor_list* monitor_cpus = NULL;

/* ===== VARIABLES ===== */   
static uint32_t pid_counter = 0;
static pthread_mutex_t mutex_pid = PTHREAD_MUTEX_INITIALIZER; 

/* ===== MONITORES ===== */
t_monitor_list* monitor_mutexes; //para manejo de block y mutex

/* ===== SEMAFOROS ===== */
sem_t sem_procesos_en_new;
sem_t sem_procesos_en_ready;
sem_t sem_cpu_disponible;
// sem_t hay_procesos_en_blocked; // checkpoint 3
// sem_t hay_que_ordenar_cola_ready; // checkpoint 3
// sem_t hay_proceso_ejecutando; // checkpoint 3
// sem_t se_produjo_desalojo; // checkpoint 3
// sem_t grado_multiprog_lo_permite; // checkpint 3


/* ===== HILOS PLANIFICADORES ===== */
pthread_t hilo_planif_corto_plazo;
pthread_t hilo_planif_largo_plazo;
// pthread_t *hilo_planif_mediano_plazo; // checkpoint 3


//-------------------------------------------------------------------//
void iniciar_estruct_planif()
{
    monitor_new = monitor_queue_create();
    monitor_ready = monitor_list_create();
    monitor_bloq = monitor_list_create();
    monitor_susp_block = monitor_list_create();
    monitor_susp_ready = monitor_list_create();
    monitor_exit = monitor_list_create();
    monitor_cpus = monitor_list_create();
    monitor_mutexes = monitor_list_create();
    colas_ready_cmn = NULL; // se crea solo si el algoritmo es CMN
    io_sleep = NULL;
    io_stdin = NULL;
    io_stdout = NULL;

}


void iniciar_semaforos_planif()
{
    sem_init(&sem_procesos_en_new, 0, 0);
    sem_init(&sem_procesos_en_ready, 0, 0);
    sem_init(&sem_cpu_disponible, 0, 0);
    sem_init(&sem_desalojo_compactacion, 0, 0);
}

void liberar_memoria_planif()
{
    // Ir agregando free/destroy
    monitor_queue_destroy(monitor_new);

    monitor_list_destroy(monitor_ready);
    monitor_list_destroy(monitor_bloq);
    monitor_list_destroy(monitor_susp_block);
    monitor_list_destroy(monitor_susp_ready);

    while(!monitor_list_is_empty(monitor_exit)) {
        t_proceso* p = monitor_list_remove(monitor_exit, 0);
        free(p->path_instrucciones);
        free(p);
    }

    monitor_list_destroy(monitor_exit);
    
    monitor_list_destroy(monitor_cpus);
    monitor_list_destroy(monitor_mutexes);

    liberar_semaforos_planif();
}


void liberar_semaforos_planif()
{
    sem_destroy(&sem_procesos_en_new);
    sem_destroy(&sem_procesos_en_ready);
    sem_destroy(&sem_cpu_disponible);
    sem_destroy(&sem_desalojo_compactacion);
}


void cambiar_estado(t_proceso *proceso, t_estado_proceso nuevo_estado)
{
    t_estado_proceso anterior = proceso->pcb.estado;

    proceso->pcb.estado = nuevo_estado;

    log_info(loggerScheduler,
             "## (%d) Pasa del estado %s al estado %s",
             proceso->pcb.pid,
             estado_a_string(anterior),
             estado_a_string(nuevo_estado));
}

char *estado_a_string(t_estado_proceso estado)
{
    switch (estado)
    {
    case NEW:
        return "NEW";
    case READY:
        return "READY";
    case EXEC:
        return "EXEC";
    case BLOCK:
        return "BLOCK";
   case SUSP_BLOCK:
        return "SUSP. BLOCK";
    case SUSP_READY:
        return "SUSP. READY";
    case EXIT:
        return "EXIT";
    default:
        return "DESCONOCIDO";
    }
}

void cambiar_prioridad(t_proceso *proceso, uint32_t nueva_prioridad)
{
    uint32_t anterior = proceso->prioridad;
    proceso->prioridad = nueva_prioridad;

    log_info(loggerScheduler,
        "## %d Cambio de prioridad: %d - %d",
        proceso->pcb.pid, anterior, nueva_prioridad);
}

void reordenar_proceso_en_ready(t_proceso* proceso, uint32_t prioridad_anterior) {

    if (algoritmo_actual != CMN) return;

    t_monitor_queue* cola_vieja = list_get(colas_ready_cmn, prioridad_anterior);
    bool estaba_en_la_cola = false;                                    

    pthread_mutex_lock(&cola_vieja->mutex);

    t_queue* nueva_q = queue_create();
    while (!queue_is_empty(cola_vieja->queue)) {
        void* elem = queue_pop(cola_vieja->queue);
        if (elem != proceso) {
            queue_push(nueva_q, elem);
        } else {
            estaba_en_la_cola = true;                                
        }
    }

    while (!queue_is_empty(nueva_q)) {
        queue_push(cola_vieja->queue, queue_pop(nueva_q));
    }
    queue_destroy(nueva_q);

    pthread_mutex_unlock(&cola_vieja->mutex);

    if (!estaba_en_la_cola) {                                         
        return;   // no estaba en READY: no hay nada que reordenar    
    }                                                                  

    // Insertar en la cola de la nueva prioridad (ya actualizada en proceso->prioridad)
    t_monitor_queue* cola_nueva = list_get(colas_ready_cmn, proceso->prioridad);
    monitor_queue_push(cola_nueva, proceso);
}  

t_proceso *crear_proceso(uint32_t prioridad, char *path_instrucciones){ 

    t_proceso *proceso = malloc(sizeof(t_proceso));

    pthread_mutex_lock(&mutex_pid);
    proceso->pcb.pid = pid_counter++;
    pthread_mutex_unlock(&mutex_pid);

    proceso->pcb.pc = 0;
    proceso->pcb.estado = NEW;
    proceso->prioridad = prioridad;
    proceso->prioridad_original = prioridad;
    proceso->path_instrucciones = strdup(path_instrucciones);

    proceso->tiempo_sleep_io = 0;
    proceso->direccion_logica_io = 0;
    proceso->tamanio_io = 0;
    proceso->timestamp_suspension = 0;

    proceso->bloqueo_id_actual = 0; 

    return proceso;
}



void cargar_algoritmo_planificacion(){

    if (strcmp(valoresScheduler.planificationAlgorithm, "FIFO") == 0){
        algoritmo_actual = FIFO;

    }else if (strcmp(valoresScheduler.planificationAlgorithm, "RR") == 0){
        algoritmo_actual = RR;
        quantum_ms = valoresScheduler.rrQuantum;

        log_info(loggerScheduler,
        "Algoritmo de planificación: %s - Quantum: %u ms",
        valoresScheduler.planificationAlgorithm,
        quantum_ms);

    }else if (strcmp(valoresScheduler.planificationAlgorithm, "CMN") == 0){ 
        algoritmo_actual = CMN;

        quantum_ms = valoresScheduler.rrQuantum;

        algoritmos_colas_cmn = valoresScheduler.queuesAlgorithms; // Array de config
        cantidad_colas_cmn = 0;

        while(algoritmos_colas_cmn[cantidad_colas_cmn] != NULL){
            cantidad_colas_cmn++;
        }
        desalojo_entre_colas_cmn = strcmp(valoresScheduler.queuePreemption, "TRUE") == 0; 

        /*
        una cola por prioridad
        colas_ready_cmn[0] = cola prioridad 0
        colas_ready_cmn[1] = cola prioridad 1
         */
        colas_ready_cmn = list_create();

        for(uint32_t i = 0; i < cantidad_colas_cmn; i++){
            list_add(colas_ready_cmn, monitor_queue_create());
        }

    }else{
        log_error(loggerScheduler,"error al cargar el algoritmo de planificacion. Algoritmo no valido");
        exit(EXIT_FAILURE);
    }
}


t_cpu* buscar_cpu_por_id(uint32_t id_cpu){
    t_cpu* encontrada = NULL;

    pthread_mutex_lock(&monitor_cpus->mutex);
    for (int i = 0; i < list_size(monitor_cpus->list); i++)
    {
        t_cpu* cpu = list_get(monitor_cpus->list, i);
        if (cpu->id == id_cpu){
            encontrada = cpu;
            break;
        }
    }
    pthread_mutex_unlock(&monitor_cpus->mutex);
    return encontrada;
}

void registrar_io(char* nombre_io, int socket_io)
{
    t_io* io = crear_io(nombre_io, socket_io);

    if (strcmp(nombre_io, "SLEEP") == 0) {
        io_sleep = io;
    }
    else if (strcmp(nombre_io, "STDIN") == 0) {
        io_stdin = io;
    }
    else if (strcmp(nombre_io, "STDOUT") == 0) {
        io_stdout = io;
    }
    else {
        log_error(loggerScheduler, "Tipo de IO invalido");
    }

    log_info(loggerScheduler, "IO %s registrada", nombre_io);
}


t_cpu* buscar_cpu_por_socket_dispatch(int socket_dispatch)
{
    t_cpu* encontrada = NULL;

    pthread_mutex_lock(&monitor_cpus->mutex);
    for (int i = 0; i < list_size(monitor_cpus->list); i++)
    {
        t_cpu* cpu = list_get(monitor_cpus->list, i);

        if (cpu->fd_dispatch == socket_dispatch)
        {
            encontrada = cpu;
            break;
        }
    }
    pthread_mutex_unlock(&monitor_cpus->mutex);

    return encontrada;
}

static t_cpu* buscar_cpu_por_cualquier_socket(int socket)
{
    t_cpu* encontrada = NULL;

    pthread_mutex_lock(&monitor_cpus->mutex);

    for (int i = 0; i < list_size(monitor_cpus->list); i++) {
        t_cpu* cpu = list_get(monitor_cpus->list, i);

        if (cpu->fd_dispatch == socket || cpu->fd_interrupt == socket) {
            encontrada = cpu;
            break;
        }
    }

    pthread_mutex_unlock(&monitor_cpus->mutex);

    return encontrada;
}

t_io* buscar_io_por_socket(int socket_io){
    if (io_sleep != NULL && io_sleep->fd == socket_io)return io_sleep;
    if (io_stdin != NULL && io_stdin->fd == socket_io)return io_stdin;
    if (io_stdout != NULL && io_stdout->fd == socket_io)return io_stdout;
    return NULL;
}


t_io* buscar_io_por_tipo(char* tipo)
{
    if (strcmp(tipo, "SLEEP") == 0){
        return io_sleep;
        }
    if (strcmp(tipo, "STDIN") == 0){
        return io_stdin;
        }
    if (strcmp(tipo, "STDOUT") == 0){
        return io_stdout;
        }

    return NULL;
}


void registrar_cpu_dispatch(uint32_t id_cpu, int socket_dispatch)
{
    t_cpu* cpu = buscar_cpu_por_id(id_cpu);

    if(cpu == NULL){
        cpu = crear_cpu(id_cpu);
    }

    pthread_mutex_lock(&cpu->mutex);
    cpu->fd_dispatch = socket_dispatch;

    if (cpu->fd_dispatch != -1 && cpu->fd_interrupt != -1 && !cpu->conectada) {
        cpu->conectada = true;
        sem_post(&sem_cpu_disponible);
        log_info(loggerScheduler, "## CPU %u Conectada", id_cpu);
    }
    pthread_mutex_unlock(&cpu->mutex);

}

void registrar_cpu_interrupt(uint32_t id_cpu, int socket_interrupt) {
    t_cpu* cpu = buscar_cpu_por_id(id_cpu);

    if (cpu == NULL) {
        cpu = crear_cpu(id_cpu);
    }
    pthread_mutex_lock(&cpu->mutex);
    cpu->fd_interrupt = socket_interrupt;

    if (cpu->fd_interrupt != -1 && cpu->fd_dispatch != -1 && !cpu->conectada) {

        cpu->conectada = true;
        sem_post(&sem_cpu_disponible);
        log_info(loggerScheduler, "## CPU %u Conectada", id_cpu);
    }
    pthread_mutex_unlock(&cpu->mutex);
}


t_cpu* crear_cpu(uint32_t id_cpu) {
    t_cpu* cpu = malloc(sizeof(t_cpu));

    cpu->id = id_cpu;
    cpu->fd_dispatch = -1;
    cpu->fd_interrupt = -1;
    cpu->proceso_actual = NULL;
    cpu->quantum_id_actual = 0;
    cpu->conectada = false;

    cpu->desalojo_por_prioridad = false; 
    cpu->pid_desalojante = 0; 
    cpu->prioridad_desalojante = 0; 

    pthread_mutex_init(&cpu->mutex, NULL);

    monitor_list_add(monitor_cpus, cpu);

    return cpu;
}

void manejar_desconexion_cpu_por_socket(int socket)
{
    t_cpu* cpu = buscar_cpu_por_cualquier_socket(socket);

    if (cpu == NULL) {
        return;
    }

    t_proceso* proceso_en_exec = NULL;
    int fd_dispatch_a_cerrar = -1;
    int fd_interrupt_a_cerrar = -1;

    pthread_mutex_lock(&cpu->mutex);

    log_warning(loggerScheduler,
                "CPU %u desconectada. Socket caído: %d",
                cpu->id,
                socket);

    proceso_en_exec = cpu->proceso_actual;
    cpu->proceso_actual = NULL;

    fd_dispatch_a_cerrar = cpu->fd_dispatch;
    fd_interrupt_a_cerrar = cpu->fd_interrupt;

    cpu->fd_dispatch = -1;
    cpu->fd_interrupt = -1;
    cpu->conectada = false;

    cpu->desalojo_por_prioridad = false;
    cpu->pid_desalojante = 0;
    cpu->prioridad_desalojante = 0;

    pthread_mutex_unlock(&cpu->mutex);

    if (fd_dispatch_a_cerrar != -1) {
        close(fd_dispatch_a_cerrar);
    }

    if (fd_interrupt_a_cerrar != -1 && fd_interrupt_a_cerrar != fd_dispatch_a_cerrar) {
        close(fd_interrupt_a_cerrar);
    }
    
    if (proceso_en_exec == NULL) {
        sem_trywait(&sem_cpu_disponible); // ?
    }    


    if (proceso_en_exec != NULL) {
        mover_a_exit_con_motivo(proceso_en_exec, "CPU_DESCONECTADA");
    }
}

bool cpu_esta_lista_para_ejecutar(t_cpu* cpu) {
    return cpu->fd_dispatch != -1 &&
           cpu->fd_interrupt != -1 &&
           cpu->proceso_actual == NULL;
}


t_io* crear_io(char* nombre_io, int socket_io)
{
    t_io* io = malloc(sizeof(t_io));

    io->tipo = strdup(nombre_io);
    io->fd = socket_io;
    io->proceso_actual = NULL;
    io->cola_bloqueados = queue_create();
    pthread_mutex_init(&io->mutex, NULL);

    return io;
}

void destruir_io(t_io* io)
{
    if (io == NULL) {
        return;
    }
    free(io->tipo);
    queue_destroy(io->cola_bloqueados);
    pthread_mutex_destroy(&io->mutex);
    free(io);
}

static void sacar_proceso_de_colas_bloqueadas(t_proceso* proceso)
{
    if (proceso == NULL) {
        return;
    }

    pthread_mutex_lock(&monitor_bloq->mutex);
    list_remove_element(monitor_bloq->list, proceso);
    pthread_mutex_unlock(&monitor_bloq->mutex);

    pthread_mutex_lock(&monitor_susp_block->mutex);
    list_remove_element(monitor_susp_block->list, proceso);
    pthread_mutex_unlock(&monitor_susp_block->mutex);
}


static void limpiar_io_global(t_io* io)
{
    if (io == NULL) {
        return;
    }

    if (io_sleep == io) {
        io_sleep = NULL;
    }

    if (io_stdin == io) {
        io_stdin = NULL;
    }

    if (io_stdout == io) {
        io_stdout = NULL;
    }
}


void manejar_desconexion_io_por_socket(int socket_io)
{
    t_io* io = buscar_io_por_socket(socket_io);

    if (io == NULL) {
        return;
    }

    log_warning(loggerScheduler,
                "IO %s desconectada en socket %d",
                io->tipo,
                socket_io);

    t_proceso* proceso_actual = NULL;
    t_list* procesos_en_espera = list_create();

    pthread_mutex_lock(&io->mutex);

    proceso_actual = io->proceso_actual;
    io->proceso_actual = NULL;

    while (!queue_is_empty(io->cola_bloqueados)) {
        t_proceso* proceso = queue_pop(io->cola_bloqueados);
        list_add(procesos_en_espera, proceso);
    }

    pthread_mutex_unlock(&io->mutex);

    limpiar_io_global(io);

    if (proceso_actual != NULL) {
        sacar_proceso_de_colas_bloqueadas(proceso_actual);
        mover_a_exit_con_motivo(proceso_actual, "IO_DESCONECTADA");
    }

    for (int i = 0; i < list_size(procesos_en_espera); i++) {
        t_proceso* proceso = list_get(procesos_en_espera, i);

        sacar_proceso_de_colas_bloqueadas(proceso);
        mover_a_exit_con_motivo(proceso, "IO_DESCONECTADA");
    }

    list_destroy(procesos_en_espera);

    io->fd = -1;
    destruir_io(io);
}

static void despertar_proceso_que_toma_mutex(t_proceso* proceso, char* nombre_mutex)
{
    if (proceso == NULL) {
        return;
    }

    if (proceso->pcb.estado == BLOCK) {
        monitor_list_remove_element(monitor_bloq, proceso);
        mover_a_ready(proceso);

        log_info(loggerScheduler,
            "## (%d) Toma el Mutex %s",
            proceso->pcb.pid,
            nombre_mutex);
        return;
    }

    if (proceso->pcb.estado == SUSP_BLOCK) {
        monitor_list_remove_element(monitor_susp_block, proceso);

        cambiar_estado(proceso, SUSP_READY);
        agregar_a_susp_ready_ordenado(proceso);

        log_info(loggerScheduler,
                    "## (%d) Toma el Mutex %s",
                    proceso->pcb.pid,
                    nombre_mutex);

        intentar_desuspender_procesos();
        return;
    }

    log_warning(loggerScheduler,
                "PID %d tomó Mutex %s pero estaba en estado inesperado: %s",
                proceso->pcb.pid,
                nombre_mutex,
                estado_a_string(proceso->pcb.estado));
}

t_mutex_so* buscar_mutex_por_nombre(char* nombre) {

    t_mutex_so* encontrado = NULL;

    pthread_mutex_lock(&monitor_mutexes->mutex);

    for (int i = 0; i < list_size(monitor_mutexes->list); i++) {
        t_mutex_so* m = list_get(monitor_mutexes->list, i);
        if (strcmp(m->nombre, nombre) == 0) {
            encontrado = m;
            break;
        }
    }

    pthread_mutex_unlock(&monitor_mutexes->mutex);

    return encontrado;
}

static void finalizar_proceso_por_error_mutex(t_cpu* cpu, char* nombre_mutex, char* operacion)
{
    pthread_mutex_lock(&cpu->mutex);
    t_proceso* proceso = cpu->proceso_actual;
    cpu->proceso_actual = NULL;
    pthread_mutex_unlock(&cpu->mutex);

    if (proceso == NULL) {
        log_error(loggerScheduler,
                  "%s: mutex '%s' no existe y la CPU %d no tenía proceso actual",
                  operacion,
                  nombre_mutex,
                  cpu->id);

        t_paquete* respuesta = crear_paquete(MUTEX_BLOQUEADO);
        adherir_buffer(respuesta, 0);
        enviar_paquete(respuesta, cpu->fd_dispatch);
        sem_post(&sem_cpu_disponible);
        return;
    }

    log_error(loggerScheduler,
              "%s: mutex '%s' no existe. Finalizo PID %d",
              operacion,
              nombre_mutex,
              proceso->pcb.pid);

    mover_a_exit_con_motivo(proceso, "MUTEX_INEXISTENTE");

    t_paquete* respuesta = crear_paquete(MUTEX_BLOQUEADO);
    adherir_buffer(respuesta, 0);
    enviar_paquete(respuesta, cpu->fd_dispatch);

    sem_post(&sem_cpu_disponible);
}

void mutex_create(char* nombre, t_cpu* cpu) {
    // Si ya existe no lo recreamos
    if (buscar_mutex_por_nombre(nombre) != NULL) {
        log_warning(loggerScheduler, "MUTEX_CREATE: '%s' ya existe", nombre);
    } else{ 

        t_mutex_so* m = malloc(sizeof(t_mutex_so));

        m->nombre = strdup(nombre);
        m->duenio = NULL;
        m->cola_esperando = queue_create();

        pthread_mutex_init(&m->mutex, NULL);

        monitor_list_add(monitor_mutexes, m);

        log_info(loggerScheduler, "Mutex '%s' creado", nombre);
    }

    t_paquete* respuesta = crear_paquete(MUTEX_OK);
    adherir_buffer(respuesta, 0);
    enviar_paquete(respuesta, cpu->fd_dispatch);
}

void mutex_lock(char* nombre, t_cpu* cpu) {
    t_mutex_so* m = buscar_mutex_por_nombre(nombre);
    if (m == NULL) {
        finalizar_proceso_por_error_mutex(cpu, nombre, "MUTEX_LOCK");
        return;
    }

    pthread_mutex_lock(&m->mutex);

    if (m->duenio == NULL) {
        // Mutex libre: el proceso lo toma y sigue ejecutando
        m->duenio = cpu->proceso_actual;
        pthread_mutex_unlock(&m->mutex);

        log_info(loggerScheduler, "## (%d) Toma el Mutex %s",
                 cpu->proceso_actual->pcb.pid, nombre);

        // Avisarle a la CPU que puede seguir
        t_paquete* respuesta = crear_paquete(MUTEX_OK);
        adherir_buffer(respuesta, 0);
        enviar_paquete(respuesta, cpu->fd_dispatch);

    } else {
        // Mutex ocupado: bloquear el proceso
        t_proceso* proceso = cpu->proceso_actual;

        queue_push(m->cola_esperando, proceso);

        if (proceso->prioridad < m->duenio->prioridad) {

            uint32_t prioridad_vieja = m->duenio->prioridad;
            cambiar_prioridad(m->duenio, proceso->prioridad);

            if (m->duenio->pcb.estado == READY) {
                reordenar_proceso_en_ready(m->duenio, prioridad_vieja);
            }
        }

        pthread_mutex_unlock(&m->mutex);

        // Sacar de la CPU antes de cambiar estado
        pthread_mutex_lock(&cpu->mutex);
        cpu->proceso_actual = NULL;
        pthread_mutex_unlock(&cpu->mutex);

        cambiar_estado(proceso, BLOCK);
        proceso->bloqueo_id_actual++;
        monitor_list_add(monitor_bloq, proceso);
        iniciar_timer_suspension(proceso);

        log_info(loggerScheduler, "(%d) Bloqueado esperando Mutex %s",
                proceso->pcb.pid, nombre);

        // Avisarle a la CPU que el proceso fue bloqueado 
        t_paquete* respuesta = crear_paquete(MUTEX_BLOQUEADO);
        adherir_buffer(respuesta, 0);
        enviar_paquete(respuesta, cpu->fd_dispatch);

        sem_post(&sem_cpu_disponible); // la CPU quedó libre
    }
}

void mutex_unlock(char* nombre, t_cpu* cpu) {
    t_mutex_so* m = buscar_mutex_por_nombre(nombre);
    if (m == NULL) {
        finalizar_proceso_por_error_mutex(cpu, nombre, "MUTEX_UNLOCK");
        return;
    }

    pthread_mutex_lock(&m->mutex);

    if (m->duenio != cpu->proceso_actual) {
        pthread_mutex_unlock(&m->mutex);

        log_error(loggerScheduler,
                "MUTEX_UNLOCK: PID %d intentó liberar el mutex %s pero no era el dueño",
                cpu->proceso_actual ? cpu->proceso_actual->pcb.pid : -1,
                nombre);

        finalizar_proceso_por_error_mutex(cpu, nombre, "MUTEX_UNLOCK_SIN_PERMISO");
        return;
    }

    log_info(loggerScheduler, "## (%d) Libera el Mutex %s",
             cpu->proceso_actual->pcb.pid, nombre);

    t_proceso* liberador = cpu->proceso_actual;
    if (liberador->prioridad != liberador->prioridad_original) {
        cambiar_prioridad(liberador, liberador->prioridad_original);
    }

    if (queue_is_empty(m->cola_esperando)) {
        m->duenio = NULL;
        pthread_mutex_unlock(&m->mutex);

    } else {
        t_proceso* siguiente = queue_pop(m->cola_esperando);
        m->duenio = siguiente;

        if (!queue_is_empty(m->cola_esperando)) {
            uint32_t mejor_prioridad = siguiente->prioridad_original;

            t_queue* temp = queue_create();
            while (!queue_is_empty(m->cola_esperando)) {
                t_proceso* esperando = queue_pop(m->cola_esperando);
                if (esperando->prioridad < mejor_prioridad) {
                    mejor_prioridad = esperando->prioridad;
                }
                queue_push(temp, esperando);
            }
            while (!queue_is_empty(temp)) {
                queue_push(m->cola_esperando, queue_pop(temp));
            }
            queue_destroy(temp);

            if (mejor_prioridad < siguiente->prioridad_original) {
                cambiar_prioridad(siguiente, mejor_prioridad);
            }
        }

        pthread_mutex_unlock(&m->mutex);

        despertar_proceso_que_toma_mutex(siguiente, nombre);
    }

    // NUEVO: avisarle a la CPU que liberó el mutex que puede seguir
    t_paquete* respuesta = crear_paquete(MUTEX_OK);
    adherir_buffer(respuesta, 0);
    enviar_paquete(respuesta, cpu->fd_dispatch);
}

void liberar_mutexes_de_proceso(t_proceso* proceso)
{
    if (proceso == NULL) {
        return;
    }

    pthread_mutex_lock(&monitor_mutexes->mutex);

    for (int i = 0; i < list_size(monitor_mutexes->list); i++) {
        t_mutex_so* m = list_get(monitor_mutexes->list, i);

        pthread_mutex_lock(&m->mutex);

        bool proceso_era_duenio = (m->duenio == proceso);

        t_queue* cola_filtrada = queue_create();

        while (!queue_is_empty(m->cola_esperando)) {
            t_proceso* esperando = queue_pop(m->cola_esperando);

            if (esperando != proceso) {
                queue_push(cola_filtrada, esperando);
            }
        }

        while (!queue_is_empty(cola_filtrada)) {
            queue_push(m->cola_esperando, queue_pop(cola_filtrada));
        }

        queue_destroy(cola_filtrada);

        if (proceso_era_duenio) {
            log_info(loggerScheduler,
                     "PID %d finaliza liberando Mutex %s",
                     proceso->pcb.pid,
                     m->nombre);

            if (proceso->prioridad != proceso->prioridad_original) {
                cambiar_prioridad(proceso, proceso->prioridad_original);
            }

            if (queue_is_empty(m->cola_esperando)) {
                m->duenio = NULL;
                pthread_mutex_unlock(&m->mutex);
            } else {
                t_proceso* siguiente = queue_pop(m->cola_esperando);
                m->duenio = siguiente;

                pthread_mutex_unlock(&m->mutex);

                despertar_proceso_que_toma_mutex(siguiente, m->nombre);
            }
        } else {
            pthread_mutex_unlock(&m->mutex);
        }
    }

    pthread_mutex_unlock(&monitor_mutexes->mutex);
}
