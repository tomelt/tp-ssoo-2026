#include "paquetes.h" 

/*FUNCIONES PAQUETES*/

t_paquete* crear_paquete(t_opcode codigo_operacion) {
    t_paquete* paquete = malloc(sizeof(t_paquete));
    paquete->opcode = codigo_operacion;

    return paquete;
}

void enviar_paquete(t_paquete* paquete, int socket_cliente) {
    int bytes = paquete->buffer->size + sizeof(t_opcode) + sizeof(unsigned int);
    void* a_enviar = serializar_paquete(paquete, bytes);

    send(socket_cliente, a_enviar, bytes, 0);

    free(a_enviar);
    eliminar_paquete(paquete);
}

void eliminar_paquete(t_paquete* paquete)
{
    free(paquete->buffer->stream);
    free(paquete->buffer);
    free(paquete);
}

/* FUNCIONES BUFFER */

void adherir_buffer(t_paquete* paquete, unsigned int size) {
    paquete->buffer = malloc(sizeof(t_buffer));
    paquete->buffer->size = size;
    paquete->buffer->offset = 0;
    paquete->buffer->stream = malloc(paquete->buffer->size);
}

void agregar_a_buffer(t_buffer* buffer, void* data, unsigned int size) {
    if(buffer->offset + size > buffer->size){
        perror("Buffer overflow");
        exit(EXIT_FAILURE);
    }
    memcpy(buffer->stream + buffer->offset, data, size);
    buffer->offset += size;
}

void eliminar_buffer(t_buffer* un_buffer)
{
    if (un_buffer != NULL)
    {
        free(un_buffer->stream);
    }
    free(un_buffer);
}

/* FUNCIONES DE AGREGAR A BUFFER */

void buffer_agregar_uint32(t_buffer* buffer, uint32_t data) {
    agregar_a_buffer(buffer, &data, sizeof(uint32_t));
}

void buffer_agregar_uint8(t_buffer* buffer, uint8_t data) {
    agregar_a_buffer(buffer, &data, sizeof(uint8_t));
}

void buffer_agregar_string(t_buffer* buffer, char* string) {
    uint32_t longitud = strlen(string) + 1;
    agregar_a_buffer(buffer, &longitud, sizeof(uint32_t));
    agregar_a_buffer(buffer, string, longitud);
}

/* FUNCIONES DE LEER BUFFER */

void leer_de_buffer(t_buffer* buffer, void* data, unsigned int size) {
    if (buffer == NULL || buffer->stream == NULL || buffer->offset + size > buffer->size) {
        fprintf(stderr, "[paquetes] leer_de_buffer: lectura invalida (stream NULL o fuera de rango) - se devuelven 0s\n");
        memset(data, 0, size);
        return;
    }
    memcpy(data, buffer->stream + buffer->offset, size);
    buffer->offset += size;
}

uint32_t buffer_leer_uint32(t_buffer* buffer) {
    uint32_t data;

    leer_de_buffer(buffer, &data, sizeof(uint32_t));

    return data;
}


uint8_t buffer_leer_uint8(t_buffer* buffer) {
    uint8_t data;

    leer_de_buffer(buffer, &data, sizeof(uint8_t));

    return data;
}


char* buffer_leer_string(t_buffer* buffer, uint32_t longitud) {
    char* data = malloc(longitud);
    leer_de_buffer(buffer, data, longitud);

    return data;
}

/* FUNCIONES DE SERIALIZAR Y DESEREALIZAR*/
void* serializar_paquete(t_paquete* paquete, int bytes) {
    void * magic = malloc(bytes);
    int desplazamiento = 0;

    memcpy(magic + desplazamiento, &(paquete->opcode), sizeof(t_opcode));
    desplazamiento += sizeof(t_opcode);
    
    memcpy(magic + desplazamiento, &(paquete->buffer->size), sizeof(unsigned int));
    desplazamiento += sizeof(unsigned int);
    
    memcpy(magic + desplazamiento, paquete->buffer->stream, paquete->buffer->size);
    desplazamiento += paquete->buffer->size;

    return magic;
}

t_paquete* recibir_paquete(int socket) {
    t_paquete* paquete = malloc(sizeof(t_paquete));
    
    // 1. Recibir el Opcode
    if (recv(socket, &(paquete->opcode), sizeof(t_opcode), MSG_WAITALL) <= 0) {
        free(paquete);
        return NULL; 
    }

    paquete->buffer = malloc(sizeof(t_buffer));

    // 2. Recibir el tamaño del payload
    if (recv(socket, &(paquete->buffer->size), sizeof(unsigned int), MSG_WAITALL) <= 0) {
        free(paquete->buffer);
        free(paquete);
        return NULL;
    }

    paquete->buffer->offset = 0;

    // 3. Recibir el payload (SOLO si hay algo que recibir)
    if (paquete->buffer->size > 0) {
        paquete->buffer->stream = malloc(paquete->buffer->size);
        
        if (recv(socket, paquete->buffer->stream, paquete->buffer->size, MSG_WAITALL) <= 0) {
            free(paquete->buffer->stream);
            free(paquete->buffer);
            free(paquete);
            return NULL;
        }
    } else {
        // Si el paquete solo trae un Opcode, el stream es NULL
        paquete->buffer->stream = NULL;
    }

    return paquete;
}