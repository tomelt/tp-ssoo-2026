#include <utils/hello.h>
#include <utils/sockets/sockets.h>
#include <cargarConfig/cargarConfig.h>
#include <string.h>
#include <utils/iniciar/iniciar.h>
#include <utils/paquetes/paquetes.h>
#include <handshake/handshake.h>

t_config* ioConfig = NULL;
configValor valoresIo;
char* identificador = NULL;
uint32_t longitud;

//Uso: ./io [Config] [Identificador]
int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Faltan parametros\n");
        return EXIT_FAILURE;
    }

    identificador = argv[2];
    longitud = strlen(identificador) + 1;

    ioConfig = iniciarConfig(argv[1]);
    cargarConfig();

    t_log* loggerIo = iniciarLog("io.log", "LogIO", valoresIo->log_level);
    log_info(loggerIo, "## IO iniciado correctamente \n");

    int socket_scheduler = iniciar_cliente(valoresIo.ipScheduler, valoresIo.puertoScheduler);\
    mandarHandshakeIO(socket_scheduler, loggerIo, identificador, longitud);
    
    log_info(loggerIo, "## Conectado a Kernel Scheduler");
}

