#include "instrucciones.h"

t_dictionary* instrucciones_por_pid;
pthread_mutex_t mutex_diccionario_instrucciones = PTHREAD_MUTEX_INITIALIZER; 

void iniciar_instrucciones() {
    instrucciones_por_pid = dictionary_create();
}

t_list* cargar_instrucciones(char* path) {
    FILE* f = fopen(path, "r");
    
    if (!f) {
        perror("Error abriendo archivo");
        return NULL;
    }

    t_list* lista = list_create();
    char* linea = NULL;
    size_t len = 0;

    while (getline(&linea, &len, f) != -1) {
        linea[strcspn(linea, "\n")] = '\0'; 
        list_add(lista, strdup(linea));
    }

    fclose(f);
    free(linea);

    return lista;
}

bool crear_proceso(int pid, char* path) {
    t_list* instrucciones = cargar_instrucciones(path);

    if (instrucciones == NULL) {
        return false;
    }

    char* key = string_itoa(pid);
    pthread_mutex_lock(&mutex_diccionario_instrucciones);
    dictionary_put(instrucciones_por_pid, key, instrucciones);
    pthread_mutex_unlock(&mutex_diccionario_instrucciones);
    free(key);

    return true;
}

char* obtener_instruccion(int pid, int pc) {
    char* key = string_itoa(pid);
    
    pthread_mutex_lock(&mutex_diccionario_instrucciones);
    t_list* lista = dictionary_get(instrucciones_por_pid, key);
    pthread_mutex_unlock(&mutex_diccionario_instrucciones); 

    free(key);

    if(lista == NULL) return NULL;
    if(pc >= list_size(lista)) return NULL;

    return list_get(lista, pc);
}

void eliminar_instrucciones(uint32_t pid) {
    char* key = string_itoa(pid);

    pthread_mutex_lock(&mutex_diccionario_instrucciones);
    t_list* instrucciones = dictionary_remove(instrucciones_por_pid, key);
    pthread_mutex_unlock(&mutex_diccionario_instrucciones);

    free(key);

    if(instrucciones != NULL) {
        list_destroy_and_destroy_elements(instrucciones, free);
    }
}