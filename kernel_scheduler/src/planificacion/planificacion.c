#include "planificacion.h"

#include <string.h> // para strdup

#include "../cargarConfig/cargarConfig.h"
#include <planif_corto_plazo/planif_corto_plazo.h>

t_io* io_sleep;
t_io* io_stdin;
t_io* io_stdout;

/* ===== VARIABLES ===== */   
static uint32_t pid_counter = 0;
static pthread_mutex_t mutex_pid = PTHREAD_MUTEX_INITIALIZER; 

/* ===== MONITORES ===== */
//t_monitor_list *monitor_ios;
<<<<<<< HEAD

=======
t_monitor_list* monitor_mutexes; //para manejo de block y mutex
>>>>>>> origin/KernelScheduler-MutexyBlock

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
    monitor_exit = monitor_list_create();
    monitor_cpus = monitor_list_create();
    //monitor_ios = monitor_list_create();
<<<<<<< HEAD

    io_sleep = NULL;
    io_stdin = NULL;
    io_stdout = NULL;
=======
    monitor_mutexes = monitor_list_create();
>>>>>>> origin/KernelScheduler-MutexyBlock

}


void iniciar_semaforos_planif()
{
    sem_init(&sem_procesos_en_new, 0, 0);
    sem_init(&sem_procesos_en_ready, 0, 0);
    sem_init(&sem_cpu_disponible, 0, 0);
}

void liberar_memoria_planif()
{
    // Ir agregando free/destroy
    monitor_queue_destroy(monitor_new);

    monitor_list_destroy(monitor_ready);
    monitor_list_destroy(monitor_bloq);
    monitor_list_destroy(monitor_exit);
    
    monitor_list_destroy(monitor_cpus);
    //monitor_list_destroy(monitor_ios);
<<<<<<< HEAD
=======
    monitor_list_destroy(monitor_mutexes);
>>>>>>> origin/KernelScheduler-MutexyBlock

    liberar_semaforos_planif();
    // liberar_mutex_planif();
    // liberar_hilos_planif();
}


void liberar_semaforos_planif()
{
    sem_destroy(&sem_procesos_en_new);
    sem_destroy(&sem_procesos_en_ready);
    sem_destroy(&sem_cpu_disponible);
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
    case EXIT:
        return "EXIT";
    default:
        return "DESCONOCIDO";
    }
}

void cambiar_prioridad(t_proceso *proceso)
{
    // TODO para CMN
}


t_proceso *crear_proceso(uint32_t prioridad, char *path_instrucciones){ 

    t_proceso *proceso = malloc(sizeof(t_proceso));

    pthread_mutex_lock(&mutex_pid);
    proceso->pcb.pid = pid_counter++;
    pthread_mutex_unlock(&mutex_pid);

    proceso->pcb.pc = 0;
    proceso->pcb.estado = NEW;
    proceso->prioridad = prioridad;
    proceso->path_instrucciones = strdup(path_instrucciones);

    proceso->tiempo_sleep_io = 0;
    proceso->direccion_logica_io = 0;
    proceso->tamanio_io = 0;
    return proceso;
}



void cargar_algoritmo_planificacion(){ // LEE EL ALGORITMO Y EL QUANTUM DEL CONFIG

    if (strcmp(valoresScheduler.planaficationAlgorithm, "FIFO") == 0){
        algoritmo_actual = FIFO;
    }else if (strcmp(valoresScheduler.planaficationAlgorithm, "RR") == 0){
        algoritmo_actual = RR;
    }else{
        log_error(loggerScheduler,"error al cargar el algoritmo de planificacion. Algoritmo no valido");
        exit(EXIT_FAILURE);
    }


    quantum_ms = valoresScheduler.rrQuantum;

    log_info(loggerScheduler, 
    "## Algoritmo de planificación: %s - Quantum: %u ms",
    valoresScheduler.planaficationAlgorithm,
    quantum_ms);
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

t_io* io_sleep  = NULL;
t_io* io_stdin  = NULL;
t_io* io_stdout = NULL;

void registrar_io(char* nombre_io, int socket_io)
{
    t_io* io = crear_io(nombre_io, socket_io);

<<<<<<< HEAD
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

=======
    io->tipo = strdup(nombre_io);
    io->fd = socket_io;
    io->ocupada = false;
    io->t_proceso_actual = NULL;
    io->cola_bloqueados = queue_create();

    pthread_mutex_init(&io->mutex, NULL);

    //no haria falta un monito de IOs
    //monitor_list_add(monitor_ios, io);

    if(strcmp(nombre_io, "SLEEP")  == 0){
        io_sleep  = io;
    } 
    else if (strcmp(nombre_io, "STDIN")  == 0){
         io_stdin  = io;
    }
    else if (strcmp(nombre_io, "STDOUT") == 0){
         io_stdout = io;
    }
    else{
    log_warning(loggerScheduler, "Tipo de IO desconocido: %s", nombre_io);
    }

>>>>>>> origin/KernelScheduler-MutexyBlock
    log_info(loggerScheduler, "## IO %s registrada", nombre_io);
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

t_io* buscar_io_por_socket(int socket_io)
{
<<<<<<< HEAD
    if (io_sleep != NULL && io_sleep->fd == socket_io){
        return io_sleep;
        }
    if (io_stdin != NULL && io_stdin->fd == socket_io){
        return io_stdin;
        }
    if (io_stdout != NULL && io_stdout->fd == socket_io){
        return io_stdout;
=======
    // como hay una instancia de cada uno podria quedar
    if (io_sleep  != NULL && io_sleep->fd  == socket_io) return io_sleep;
    if (io_stdin  != NULL && io_stdin->fd  == socket_io) return io_stdin;
    if (io_stdout != NULL && io_stdout->fd == socket_io) return io_stdout;
    return NULL;

    /*
    t_io* encontrado = NULL;

    pthread_mutex_lock(&monitor_ios->mutex);
    for (int i = 0; i < list_size(monitor_ios->list); i++)
    {
        t_io* io = list_get(monitor_ios->list, i);

        if (io->fd == socket_io)
        {
            encontrado = io;
            break;
>>>>>>> origin/KernelScheduler-MutexyBlock
        }

<<<<<<< HEAD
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
    if (cpu->fd_dispatch != -1 && cpu->fd_interrupt != -1 && cpu->proceso_actual == NULL) {
        sem_post(&sem_cpu_disponible);
        log_info(loggerScheduler, "## CPU %d Conectada", id_cpu);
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

    if (cpu->fd_interrupt != -1 && cpu->fd_dispatch != -1 && cpu->proceso_actual == NULL) {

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

    pthread_mutex_init(&cpu->mutex, NULL);

    monitor_list_add(monitor_cpus, cpu);

    return cpu;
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

// solo esta disponible la cpu si esta completa
=======
    return encontrado;
    */
}

void enviar_o_encolar_io(t_io* io, t_proceso* proceso) {
    pthread_mutex_lock(&io->mutex);

    if (!io->ocupada) {
        io->proceso_actual = proceso;
        io->ocupada        = true;
        pthread_mutex_unlock(&io->mutex);

        enviar_sleep_a_io(io, proceso->pcb.pid, proceso->tiempo_sleep);

    } else {
        queue_push(io->cola_bloqueados, proceso);
        pthread_mutex_unlock(&io->mutex);

        log_info(loggerScheduler, "## (%d) encolado esperando IO %s",
                 proceso->pcb.pid, io->tipo);
    }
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

void mutex_create(char* nombre) {
    // Si ya existe no lo recreamos
    if (buscar_mutex_por_nombre(nombre) != NULL) {
        log_warning(loggerScheduler, "MUTEX_CREATE: '%s' ya existe", nombre);
        return;
    }

    t_mutex_so* m = malloc(sizeof(t_mutex_so));

    m->nombre = strdup(nombre);
    m->duenio = NULL;
    m->cola_esperando = queue_create();

    pthread_mutex_init(&m->mutex, NULL);

    monitor_list_add(monitor_mutexes, m);

    log_info(loggerScheduler, "## Mutex '%s' creado", nombre);
}

void mutex_lock(char* nombre, t_cpu* cpu) {
    t_mutex_so* m = buscar_mutex_por_nombre(nombre);
    if (m == NULL) {
        log_error(loggerScheduler, "MUTEX_LOCK: mutex '%s' no existe", nombre);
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
        pthread_mutex_unlock(&m->mutex);

        // Sacar de la CPU antes de cambiar estado
        pthread_mutex_lock(&cpu->mutex);
        cpu->proceso_actual = NULL;
        pthread_mutex_unlock(&cpu->mutex);

        cambiar_estado(proceso, BLOCK);
        monitor_list_add(monitor_bloq, proceso);

        log_info(loggerScheduler, "## (%d) Bloqueado esperando Mutex %s",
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
        log_error(loggerScheduler, "MUTEX_UNLOCK: mutex '%s' no existe", nombre);
        return;
    }

    pthread_mutex_lock(&m->mutex);

    log_info(loggerScheduler, "## (%d) Libera el Mutex %s",
             cpu->proceso_actual->pcb.pid, nombre);

    if (queue_is_empty(m->cola_esperando)) {
        // Nadie esperaba: mutex queda libre
        m->duenio = NULL;
        pthread_mutex_unlock(&m->mutex);

    } else {
        // Hay alguien esperando: le damos el mutex
        t_proceso* siguiente = queue_pop(m->cola_esperando);
        m->duenio = siguiente;
        pthread_mutex_unlock(&m->mutex);

        // Sacarlo de bloqueados y mandarlo a ready
        monitor_list_remove_element(monitor_bloq, siguiente);

        mover_a_ready(siguiente);

        log_info(loggerScheduler, "## (%d) Toma el Mutex %s ",
                 siguiente->pcb.pid, nombre);
    }

}
>>>>>>> origin/KernelScheduler-MutexyBlock
