#include "instrucciones.h"

t_dictionary* instrucciones_por_pid;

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
        linea[strcspn(linea, "\n")] = '\0'; // sacar \n
        list_add(lista, strdup(linea));
    }

    fclose(f);
    free(linea);

    return lista;
}

void crear_proceso(int pid, char* path) {
    t_list* instrucciones = cargar_instrucciones(path);

    if(!instrucciones) return;

    char* key = string_itoa(pid);
    dictionary_put(instrucciones_por_pid, key, instrucciones);
}

char* obtener_instruccion(int pid, int pc) {
    char* key = string_itoa(pid);
    t_list* lista = dictionary_get(instrucciones_por_pid, key);

    if (!lista) return NULL;
    if (pc >= list_size(lista)) return NULL;

    return list_get(lista, pc);
}

void manejar_crear_proceso(t_buffer* buffer) {
    int pid = buffer_leer_uint32(buffer);
    uint32_t longitud_path = buffer_leer_uint32(buffer);
    char* path = buffer_leer_string(buffer, longitud_path);

    t_list* instrucciones = cargar_instrucciones(path);
    //guardar_instrucciones(pid, instrucciones);
}

void manejar_pedir_instruccion(int socket, t_buffer* buffer) {
    int pid = buffer_leer_uint32(buffer);
    int pc = buffer_leer_uint32(buffer);

    char* instruccion = obtener_instruccion(pid, pc);

    t_paquete* resp = crear_paquete(INSTRUCCION);
    buffer_agregar_string(resp->buffer, strlen(instruccion) + 1,instruccion);

    enviar_paquete(resp, socket);
    eliminar_paquete(resp);
}