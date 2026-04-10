#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>

t_config* memoriaConfig = NULL;
configValor valoresMemory;

int main(int argc, char* argv[]) {
    saludar("kernel_memory");
    memoriaConfig = iniciarConfig("memory.config");
    copiarConfig();

    t_log* loggerMemory = iniciarLog("kernelMemory.log", "LogKernelMemory", valoresMemory.log_level);
    log_info(loggerMemory, "## Kernel Memory iniciado correctamente");

    int socketServidorMemoria = iniciar_server(valoresMemory.puertoMemoria);

    while(1){
        size_t aux_bytes;

        int32_t handshake = 0;
        int32_t result_ok = 1;
        int32_t result_error = 0;

        int socket_cliente = esperar_cliente(loggerMemory, "Kernel Memory", socketServidorMemoria);

        aux_bytes = recv(socket_cliente, &handshake, sizeof(int32_t), MSG_WAITALL);

        if (handshake) {
            aux_bytes = send(socket_cliente, &result_ok, sizeof(int32_t), 0);
        } else {
            aux_bytes = send(socket_cliente, &result_error, sizeof(int32_t), 0);
        }
    }

    return 0;
}


