#include "./utils/paquetes/paquetes.h"
#include "./utils/paquetes/serializar/serializar.h"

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

void eliminar_buffer(t_buffer* un_buffer)
{
    if (un_buffer != NULL)
    {
        free(un_buffer->stream);
    }
    free(un_buffer);
}
