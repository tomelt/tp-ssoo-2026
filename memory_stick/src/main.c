#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <utils/sockets/sockets.h>
#include <cargarConfig/cargarConfig.h>

t_config* stickConfig = NULL;
configValor valoresStick;

int main(int argc, char* argv[]) {
    size_t aux_bytes;

    int32_t handshake_client = 1;
    int32_t handshake_client_result;

    saludar("memory_stick");
    stickConfig = iniciarConfig("stick.config");
    copiarConfig();

    t_log* loggerStick = iniciarLog("memoryStick.log", "LogMemoryStick", valoresStick.log_level);
    log_info(loggerStick, "## MEMORY STICK iniciado correctamente");


    int socket_memoria = iniciar_cliente(valoresStick.ipMemoria, valoresStick.puertoMemoria);

    aux_bytes = send(socket_memoria, &handshake_client, sizeof(int32_t), 0);
    aux_bytes = recv(socket_memoria, &handshake_client_result, sizeof(int32_t), MSG_WAITALL);

    if (handshake_client_result) {
        log_info(loggerStick, "Conexion correcta");
    } else {
        log_error(loggerStick, "Conexion fallida");
    }

    int socketServidorStick = iniciar_server(valoresStick.puertoStick);

    while(1){
        int32_t handshake = 0;
        int32_t result_ok = 1;
        int32_t result_error = 0;

        int socket_cpu = esperar_cliente(loggerStick, "Memory Stick", socketServidorStick);

        aux_bytes = recv(socket_cpu, &handshake, sizeof(int32_t), MSG_WAITALL);

        if (handshake) {
            aux_bytes = send(socket_cpu, &result_ok, sizeof(int32_t), 0);
        } else {
            aux_bytes = send(socket_cpu, &result_error, sizeof(int32_t), 0);
        }
    }

    return 0;
}
