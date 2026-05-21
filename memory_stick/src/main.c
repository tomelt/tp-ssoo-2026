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
    /*
    int aux_bytes = send(socket_memoria, &handshake_client, sizeof(int32_t), 0);
    int aux_bytes = recv(socket_memoria, &handshake_client_result, sizeof(int32_t), MSG_WAITALL);

    if (handshake_client_result) {
        log_info(loggerStick, "Conexion correcta");
    } else {
        log_error(loggerStick, "Conexion fallida");
    }*/

    int socketServidorStick = iniciar_server(valoresStick.puertoStick);

    while(1){
        int socketCpu = esperar_cliente(loggerStick, "Memory Stick", socketServidorStick);
        //LOGICA ATENDER CPU
    }

    return 0;
}
