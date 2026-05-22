#ifndef HANDSHAKECPU_H_
#define HANDSHAKECPU_H_

#include <utils/handshake/handshake.h>
#include <utils/paquetes/paquetes.h>
#include <cargarConfig/cargarConfig.h>

void mandarHandshakeCPU(int, uint32_t);
void mandarHandshakeInterrupt(int, uint32_t id);
void mandarHandshakeDispatch(int, uint32_t id);


#endif