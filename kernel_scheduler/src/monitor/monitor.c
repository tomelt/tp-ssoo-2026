#include "monitor.h"
#include <stdlib.h>

// COLAS

t_monitor_queue* monitor_queue_create() {
    t_monitor_queue* m = malloc(sizeof(t_monitor_queue));
    m->queue = queue_create();
    pthread_mutex_init(&m->mutex, NULL);
    return m;
}

void monitor_queue_push(t_monitor_queue* m, void* elemento) {
    pthread_mutex_lock(&m->mutex);
        queue_push(m->queue, elemento);
    pthread_mutex_unlock(&m->mutex);
}

void* monitor_queue_pop(t_monitor_queue* m) {
    pthread_mutex_lock(&m->mutex);
        void* elemento = queue_pop(m->queue);
    pthread_mutex_unlock(&m->mutex);
    return elemento;
}

int monitor_queue_size(t_monitor_queue* m) {
    pthread_mutex_lock(&m->mutex);
        int size = queue_size(m->queue);
    pthread_mutex_unlock(&m->mutex);
    return size;
}

bool monitor_queue_is_empty(t_monitor_queue* m) {
    pthread_mutex_lock(&m->mutex);
        bool vacia = queue_is_empty(m->queue);
    pthread_mutex_unlock(&m->mutex);
    return vacia;
}

void monitor_queue_destroy(t_monitor_queue* m) {
    pthread_mutex_lock(&m->mutex);
        queue_destroy(m->queue);
    pthread_mutex_unlock(&m->mutex);
    pthread_mutex_destroy(&m->mutex);
    free(m);
}

// LISTAS

t_monitor_list* monitor_list_create() {
    t_monitor_list* m = malloc(sizeof(t_monitor_list));
    m->list = list_create();
    pthread_mutex_init(&m->mutex, NULL);
    return m;
}

void monitor_list_add(t_monitor_list* m, void* elemento) {
    pthread_mutex_lock(&m->mutex);
        list_add(m->list, elemento);
    pthread_mutex_unlock(&m->mutex);
}

void monitor_list_add_sorted(t_monitor_list* m, void* elemento,
                              bool(*comparator)(void*, void*)) {
    pthread_mutex_lock(&m->mutex);
        list_add_sorted(m->list, elemento, comparator);
    pthread_mutex_unlock(&m->mutex);
}

void* monitor_list_remove(t_monitor_list* m, int index) {
    pthread_mutex_lock(&m->mutex);
        void* elemento = list_remove(m->list, index);
    pthread_mutex_unlock(&m->mutex);
    return elemento;
}

void* monitor_list_get(t_monitor_list* m, int index) {
    pthread_mutex_lock(&m->mutex);
        void* elemento = list_get(m->list, index);
    pthread_mutex_unlock(&m->mutex);
    return elemento;
}

void* monitor_list_find(t_monitor_list* m, bool(*condicion)(void*)) {
    pthread_mutex_lock(&m->mutex);
        void* elemento = list_find(m->list, condicion);
    pthread_mutex_unlock(&m->mutex);
    return elemento;
}

void monitor_list_remove_element(t_monitor_list* m, void* elemento) {
    pthread_mutex_lock(&m->mutex);
        list_remove_element(m->list, elemento);
    pthread_mutex_unlock(&m->mutex);
}

int monitor_list_size(t_monitor_list* m) {
    pthread_mutex_lock(&m->mutex);
        int size = list_size(m->list);
    pthread_mutex_unlock(&m->mutex);
    return size;
}

bool monitor_list_is_empty(t_monitor_list* m) {
    pthread_mutex_lock(&m->mutex);
        bool vacia = list_is_empty(m->list);
    pthread_mutex_unlock(&m->mutex);
    return vacia;
}

void monitor_list_destroy(t_monitor_list* m) {
    pthread_mutex_lock(&m->mutex);
        list_destroy(m->list);
    pthread_mutex_unlock(&m->mutex);
    pthread_mutex_destroy(&m->mutex);
    free(m);
}