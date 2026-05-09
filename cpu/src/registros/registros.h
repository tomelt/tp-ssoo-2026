#ifndef REGISTROS_H_
#define REGISTROS_H_
 
#include <stdint.h>
#include <string.h>
 
typedef struct {
    uint32_t pc;
    uint8_t ax;
    uint8_t bx;
    uint8_t cx;
    uint8_t dx;
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t si;
    uint32_t di;
} t_registros;
 
void inicializar_registros(t_registros* registros);
 
#endif
 
