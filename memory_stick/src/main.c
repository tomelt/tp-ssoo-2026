#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <utils/sockets/sockets.h>
#include <utils/paquetes/paquetes.h>
#include <utils/handshake/handshake.h>
#include <utils/hilos/hilos.h>
#include <cargarConfig/cargarConfig.h>
#include <handshake/handshake.h>
#include <atenderCpu/atenderCpu.h>
#include <pthread.h>
#include <stdlib.h>

t_config* stickConfig = NULL;
configValor valoresStick;

void* memoria = NULL;
uint32_t tamanio_memoria;
int memory_delay;

//Uso: ./memory_stick [Archivo Config] [Tamaño]
int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Uso: ./memory_stick [Archivo Config] [Tamaño]\n");
        return EXIT_FAILURE;
    }
    tamanio_memoria = (uint32_t) atoi(argv[2]);
    stickConfig = iniciarConfig(argv[1]);
    copiarConfig();
    memory_delay = valoresStick.memoryDelay;
    t_log* loggerMS = iniciarLog("memory_stick.log", "LogMemoryStick", valoresStick.log_level);
    memoria = malloc(tamanio_memoria);
    if (memoria == NULL) {
        log_error(loggerMS, "No se pudo reservar memoria");
        return EXIT_FAILURE;
    }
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
