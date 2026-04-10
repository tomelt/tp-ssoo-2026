#include "paquetes.h" 

t_paquete* crear_paquete(t_opcode codigo_operacion) {
    t_paquete* paquete = malloc(sizeof(t_paquete));
    paquete->opcode = codigo_operacion;

    return paquete;
}

void adherir_buffer(t_paquete* paquete, unsigned int size) {
    paquete->buffer = malloc(sizeof(t_buffer));
    paquete->buffer->size = size;
    paquete->buffer->offset = 0;
    paquete->buffer->stream = malloc(paquete->buffer->size);
}

void agregar_a_buffer(t_buffer* buffer, void* data, unsigned int size) {
    memcpy(buffer->stream + buffer->offset, data, size);
    buffer->offset += size;
}

void leer_de_buffer(t_buffer* buffer, void* data, unsigned int size) {
    memcpy(data, buffer->stream + buffer->offset, size);
    buffer->offset += size;
}

void buffer_agregar_uint32(t_buffer* buffer, uint32_t data) {
    agregar_a_buffer(buffer, &data, sizeof(uint32_t));
}

void buffer_agregar_uint8(t_buffer* buffer, uint8_t data) {
    agregar_a_buffer(buffer, &data, sizeof(uint8_t));
}

void buffer_agregar_string(t_buffer* buffer, uint32_t longitud, char* string) {
    agregar_a_buffer(buffer, &longitud, sizeof(uint32_t));
    agregar_a_buffer(buffer, string, longitud);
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

void* serializar_paquete(t_paquete* paquete, uint32_t bytes)
{
    void * magic = malloc(bytes);
    int desplazamiento = 0;

    memcpy(magic + desplazamiento, &(paquete->opcode), sizeof(uint32_t));
    desplazamiento+= sizeof(uint32_t);
    memcpy(magic + desplazamiento, &(paquete->buffer->size), sizeof(uint32_t));
    desplazamiento+= sizeof(uint32_t);
    memcpy(magic + desplazamiento, paquete->buffer->stream, paquete->buffer->size);
    desplazamiento+= paquete->buffer->size;

    return magic;
}

void enviar_paquete(t_paquete* paquete, int socket_cliente)
{
    int bytes = paquete->buffer->size + sizeof(int) + sizeof(unsigned int);
    void* a_enviar = serializar_paquete(paquete, bytes);

    send(socket_cliente, a_enviar, bytes, 0);

    free(a_enviar);
    eliminar_paquete(paquete);
}

void deserializar_paquete(int socket, t_log* logger){
    t_paquete* paquete = malloc(sizeof(t_paquete));
    paquete->buffer = malloc(sizeof(t_buffer));

    recv(socket, &(paquete->opcode), sizeof(t_opcode), MSG_WAITALL);
    recv(socket, &(paquete->buffer->size), sizeof(unsigned int), MSG_WAITALL);
    paquete->buffer->stream = malloc(paquete->buffer->size);
    recv(socket, paquete->buffer->stream, paquete->buffer->size, MSG_WAITALL);

    // Ahora en función del código recibido procedemos a deserializar el resto
    switch(paquete->opcode) {
    case IO_HANDSHAKE:
        t_handshake handshake;
        leer_de_buffer(paquete->buffer, &(handshake.modulo), sizeof(t_modulos));
        leer_de_buffer(paquete->buffer, &(handshake.id), sizeof(int32_t));
        log_info(logger, "##IO con PID <%d> se ha conectado", handshake.id);
        eliminar_paquete(paquete);
        break;
    }
}

void eliminar_buffer(t_buffer* un_buffer)
{
    if (un_buffer != NULL)
    {
        free(un_buffer->stream);
    }
    free(un_buffer);
}

void eliminar_paquete(t_paquete* paquete)
{
    free(paquete->buffer->stream);
    free(paquete->buffer);
    free(paquete);
}