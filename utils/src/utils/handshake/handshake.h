#ifndef HANDSHAKE_H_
#define HANDSHAKE_H_

#include <utils/paquetes/paquetes.h>
#include <utils/paquetes/buffer/buffer.h>
#include <utils/paquetes/serializar/serializar.h>

void mandarHandshake(int , uint32_t, t_opcode );
void mandarHandshakeVacio(int , t_opcode );
void resultadoHandshake(int , char* , t_log* );
void mandarHandshakeString(int , char* , t_opcode );
void mandarHandshakeMasDeUnParametro(int, uint32_t, uint32_t, t_opcode);

#endif