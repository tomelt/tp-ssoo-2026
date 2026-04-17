#include "main.h"

int main(int argc, char* argv[]) {
    t_config* stickConfig = NULL;
    configValor* valoresStick = malloc(sizeof(configValor));

    saludar("memory_stick");
    stickConfig = iniciarConfig("stick.config");
    copiarConfig(stickConfig, valoresStick);

    t_log* loggerStick = iniciarLog("memoryStick.log", "LogMemoryStick", valoresStick->log_level);
    log_info(loggerStick, "## MEMORY STICK iniciado correctamente");


    int socket_memoria = iniciar_cliente(valoresStick->ipMemoria, valoresStick->puertoMemoria);

    handshake_cliente(socket_memoria, loggerStick);

    int socketServidorStick = iniciar_server(valoresStick->puertoStick);

    while(1){
        int socket_cliente = esperar_cliente(loggerStick, "Memory Stick", socketServidorStick);

        handshake_server(socket_cliente, loggerStick);
    }

    return 0;
}
