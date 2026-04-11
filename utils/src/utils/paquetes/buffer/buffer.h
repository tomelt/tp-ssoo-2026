#ifndef BUFFER_H_
#define BUFFER_H_

#include <stdint.h>

typedef struct
{
  uint32_t size;
  uint32_t offset;
  void* stream;
} t_buffer;

void agregar_a_buffer(t_buffer* buffer, void* data, unsigned int size);
void leer_de_buffer(t_buffer* buffer, void* data, unsigned int size);
void buffer_agregar_uint32(t_buffer* buffer, uint32_t data);
void buffer_agregar_uint8(t_buffer* buffer, uint8_t data);
void buffer_agregar_string(t_buffer* buffer, uint32_t longitud, char* string);
uint32_t buffer_leer_uint32(t_buffer* buffer);
uint8_t buffer_leer_uint8(t_buffer* buffer);
char* buffer_leer_string(t_buffer* buffer, uint32_t longitud);
void eliminar_buffer(t_buffer* un_buffer);


#endif
