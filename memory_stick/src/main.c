#include <errno.h>
#include <commons/error.h>
#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <utils/sockets/sockets.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/handshake/handshake.h>
#include <handshake/handshake.h>


//Uso: ./memory_stick [Config] [Tamaño]
int main(int argc, char* argv[]) {
    if (argc < 3) {
        errno = 22;
        error_show("Faltan parametros");
        abort();
    }

    t_config* stickConfig = iniciarConfig(argv[1]);
    configValor *valoresStick = copiarConfig(stickConfig, argv[2]);
    t_log* loggerStick = iniciarLog("memoryStick.log", "LogMemoryStick", valoresStick->log_level);
    
    log_info(loggerStick, "## MEMORY STICK iniciado correctamente");


    int socket_memoria = iniciar_cliente(valoresStick->ipMemoria, valoresStick->puertoMemoria);

    mandarHandshakeMS(socket_memoria, loggerStick, valoresStick->tamMemory);
    log_info (loggerStick, "## Conectado a Kernel Memory");

    int socketServidorStick = iniciar_server(valoresStick->puertoStick);

    while(1){
        int socketCpu = esperar_cliente(loggerStick, "Memory Stick", socketServidorStick);
        //LOGICA ATENDER CPU
    }

    return 0;
}
