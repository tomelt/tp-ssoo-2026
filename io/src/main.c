#include <utils/hello.h>
#include <utils/sockets/sockets.h>
#include <cargarConfig/cargarConfig.h>
#include <string.h>
#include <utils/iniciar/iniciar.h>
#include <utils/paquetes/paquetes.h>

t_config* ioConfig = NULL;
configValor valoresIo;

int main(int argc, char* argv[]) {
    size_t aux_bytes;

    int32_t handshake = 1;
    int32_t handshake_result = 0;

    saludar("Hola desde io!");
    ioConfig = iniciarConfig("io.config");
    cargarConfig();

    t_log* loggerIo = iniciarLog("io.log", "LogIO", valoresIo.log_level);
    log_info(loggerIo, "## IO iniciado correctamente");

    int socket_scheduler = iniciar_cliente(valoresIo.ipScheduler, valoresIo.puertoScheduler);\
    log_info(loggerIo, "## Conectado a Kernel Scheduler");

    aux_bytes = send(socket_scheduler, &handshake, sizeof(int32_t), 0);
    aux_bytes = recv(socket_scheduler, &handshake_result, sizeof(int32_t), MSG_WAITALL);

    if (handshake_result) {
        log_info(loggerIo, "Conexion correcta");
    } else {
        log_error(loggerIo, "Conexion fallida");
    }
    
    /*
    t_handshake handIO = HAND_IO;
    t_handshake resultado;

    t_paquete* paqueteHandshakeConKS = crear_paquete(IO_HANDSHAKE); 
    adherir_buffer(paqueteHandshakeConKS, sizeof("io"));
    buffer_agregar_string(paqueteHandshakeConKS, sizeof("io"), "io");
    serializar_paquete(paqueteHandshakeConKS, sizeof(paqueteHandshakeConKS));
    enviar_paquete(paqueteHandshakeConKS, socket_scheduler);

    recv(socket_scheduler, &resultado, sizeof(t_handshake), MSG_WAITALL);
    */
}

