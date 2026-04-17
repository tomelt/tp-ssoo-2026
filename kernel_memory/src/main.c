#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>


int main(int argc, char* argv[]) {
    t_config* memoriaConfig = NULL;
    configValor* valoresMemory = malloc(sizeof(configValor));

    saludar("kernel_memory");
    memoriaConfig = iniciarConfig("memory.config");
    copiarConfig(memoriaConfig, valoresMemory);

    t_log* loggerMemory = iniciarLog("kernelMemory.log", "LogKernelMemory", valoresMemory->log_level);
    log_info(loggerMemory, "## Kernel Memory iniciado correctamente \n");

    int socketServidorMemoria = iniciar_server(valoresMemory->puertoMemoria);

    while(1){
        int socket_cliente = esperar_cliente(loggerMemory, "Kernel Memory", socketServidorMemoria);

        handshake_server(socket_cliente, loggerMemory);
    }


    return 0;
}


