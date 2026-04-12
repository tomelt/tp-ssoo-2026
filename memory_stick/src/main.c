#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <utils/sockets/sockets.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/handshake/handshake.h>
#include <handshake/handshake.h>

t_config* stickConfig = NULL;
configValor valoresStick;

//Uso: ./memory_stick [Config] [Tamaño]
int main(int argc, char* argv[]) {
    if (argc < 3)
    {
      printf ("Faltan parametros \n");
      return EXIT_FAILURE;
    }

    uint32_t tamanioStick = atoi(argv[2]);

    stickConfig = iniciarConfig(argv[1]);
    copiarConfig();

    t_log* loggerStick = iniciarLog("memoryStick.log", "LogMemoryStick", valoresStick.log_level);
    log_info(loggerStick, "## MEMORY STICK iniciado correctamente");


    int socket_memoria = iniciar_cliente(valoresStick.ipMemoria, valoresStick.puertoMemoria);

    mandarHandshakeMS(socket_memoria, loggerStick, tamanioStick);
    log_info (loggerStick, "## Conectado a Kernel Memory");

    int socketServidorStick = iniciar_server(valoresStick.puertoStick);

    while(1){
        int socketCpu = esperar_cliente(loggerStick, "Memory Stick", socketServidorStick);
        //LOGICA ATENDER CPU
    }

    return 0;
}
