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

    // PRIMERO: ponerse a escuchar (las conexiones entrantes quedan en el backlog)
    // Esto DEBE ir antes de avisarle a KM dónde escuchamos, porque KM se conecta
    // apenas recibe el INFO_STICK.
    int socket_servidor = iniciar_server(valoresStick.puertoStick);

    // DESPUÉS: conectarse a KM y avisarle dónde estamos escuchando
    int socket_memoria = iniciar_cliente(valoresStick.ipMemoria, valoresStick.puertoMemoria);
    mandarHandshakeMS(socket_memoria, tamanio_memoria);
    resultadoHandshake(socket_memoria, "KERNEL MEMORY", loggerMS);
    log_info(loggerMS, "## Conectado a Kernel Memory");

    enviar_info_stick(socket_memoria, valoresStick.ipPropia, valoresStick.puertoStick);

    // Hilo dedicado a atender pedidos que lleguen por el socket del handshake con KM
    argsCliente* args_km = paqueteHilo(loggerMS, socket_memoria);
    pthread_t hilo_km;
    pthread_create(&hilo_km, NULL, hilo_atender_cliente, (void*)args_km);
    pthread_detach(hilo_km);

    while (1) {
        int socket_cliente = esperar_cliente(loggerMS, "Memory Stick", socket_servidor);
        if (socket_cliente == -1) continue;
        argsCliente* args = paqueteHilo(loggerMS, socket_cliente);
        pthread_t hilo;
        pthread_create(&hilo, NULL, hilo_atender_cliente, (void*)args);
        pthread_detach(hilo);
    }
    return 0;
}