#include "handshake.h"

void resultadoHandshake(int socketServidor, char* modulo, t_log* loggerModulo){
    int32_t resultado = 0;

    int bytes_recibidos = recv(socketServidor, &resultado, sizeof(int32_t), MSG_WAITALL);

    if (bytes_recibidos <= 0) {
        log_error(loggerModulo, "Se perdió la conexión con %s durante el handshake", modulo);
        exit(1);
    }

    if (resultado == 1) {
        log_info(loggerModulo, "HANDSHAKE %s OK", modulo);
    } else {
        log_error(loggerModulo, "%s HANDSHAKE ERROR", modulo);
        exit(1);
    }
}