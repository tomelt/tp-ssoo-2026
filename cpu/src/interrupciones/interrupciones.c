#include "interrupciones.h"
#include <utils/hilos/hilos.h>
#include <pthread.h>
#include <stdlib.h>

static bool interrupcion_pendiente = false;
static t_opcode tipo_interrupcion = INTERRUPCION_FIN_QUANTUM;
static pthread_mutex_t mutex_interrupcion = PTHREAD_MUTEX_INITIALIZER;

static void* hilo_interrupciones(void* arg) {
    argsCliente* args = (argsCliente*)arg;
    int socket = args->socketCliente;
    t_log* logger = args->logger;
    free(args);

    while (1) {
        // recv BLOQUEANTE: el hilo duerme en el kernel hasta que llega un paquete completo.
        // Sin espera activa, y sin el bug del socket no bloqueante + MSG_WAITALL.
        t_paquete* paquete = recibir_paquete(socket);
        if (paquete == NULL) {
            log_error(logger, "Se perdió la conexión de interrupciones con Kernel Scheduler");
            exit(EXIT_FAILURE);
        }

        pthread_mutex_lock(&mutex_interrupcion);
        interrupcion_pendiente = true;
        tipo_interrupcion = paquete->opcode;
        pthread_mutex_unlock(&mutex_interrupcion);

        eliminar_paquete(paquete);
    }
    return NULL;
}

void iniciar_interrupciones(int socket_interrupt, t_log* logger) {
    argsCliente* args = paqueteHilo(logger, socket_interrupt);
    pthread_t hilo;
    pthread_create(&hilo, NULL, hilo_interrupciones, (void*)args);
    pthread_detach(hilo);
}

bool consumir_interrupcion(t_opcode* tipo_out) {
    pthread_mutex_lock(&mutex_interrupcion);
    bool habia = interrupcion_pendiente;
    if (habia && tipo_out != NULL) {
        *tipo_out = tipo_interrupcion;
    }
    interrupcion_pendiente = false;
    pthread_mutex_unlock(&mutex_interrupcion);
    return habia;
}

void limpiar_interrupcion(void) {
    pthread_mutex_lock(&mutex_interrupcion);
    interrupcion_pendiente = false;
    pthread_mutex_unlock(&mutex_interrupcion);
}