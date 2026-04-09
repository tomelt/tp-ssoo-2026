#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <utils/sockets/sockets.h>
#include <cargarConfig/cargarConfig.h>

t_config* stickConfig = NULL;
configValor valoresStick;

int main(int argc, char* argv[]) {
    saludar("memory_stick");
    stickConfig = iniciarConfig("stick.config");
    copiarConfig();

    t_log* loggerStick = iniciarLog("memoryStick.log", "LogMemoryStick", valoresStick.log_level);
    log_info(loggerStick, "## MEMORY STICK iniciado correctamente");


    int socket_memoria = iniciar_cliente(valoresStick.ipMemoria, valoresStick.puertoMemoria);

    int socketServidorStick = iniciar_server(valoresStick.puertoStick);

    while(1){
        int socket_cpu = esperar_cliente(loggerStick, "Memory Stick", socketServidorStick);
    }

    return 0;
}
