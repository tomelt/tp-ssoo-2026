#ifndef MONITOR_H_
#define MONITOR_H_

#include <pthread.h>
#include <commons/collections/queue.h>
#include <commons/collections/list.h>
#include <stdbool.h>

//MONITOR COLAS
typedef struct {
    t_queue*        queue;
    pthread_mutex_t mutex;
} t_monitor_queue;

// MONITOR LISTAS
typedef struct {
    t_list*         list;
    pthread_mutex_t mutex;
} t_monitor_list;

// COLAS
t_monitor_queue* monitor_queue_create();
void   monitor_queue_push(t_monitor_queue* m, void* elemento);
void*  monitor_queue_pop(t_monitor_queue* m);
int    monitor_queue_size(t_monitor_queue* m);
bool   monitor_queue_is_empty(t_monitor_queue* m);
void   monitor_queue_destroy(t_monitor_queue* m);

// LISTAS
t_monitor_list* monitor_list_create();
void   monitor_list_add(t_monitor_list* m, void* elemento);
void   monitor_list_add_sorted(t_monitor_list* m, void* elemento,
                                bool(*comparator)(void*, void*));
void*  monitor_list_remove(t_monitor_list* m, int index);
void*  monitor_list_get(t_monitor_list* m, int index);
void*  monitor_list_find(t_monitor_list* m, bool(*condicion)(void*));
void   monitor_list_remove_element(t_monitor_list* m, void* elemento);
int    monitor_list_size(t_monitor_list* m);
bool   monitor_list_is_empty(t_monitor_list* m);
void   monitor_list_destroy(t_monitor_list* m);

#endif