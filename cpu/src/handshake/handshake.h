#ifndef HANDSHAKECPU_H_
#define HANDSHAKECPU_H_
#include <utils/handshake/handshake.h>
#include <utils/paquetes/paquetes.h>

void mandarHandshakeCPU(int socket, t_opcode tipo, uint32_t id_cpu);

#endif