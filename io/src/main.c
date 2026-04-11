#include <utils/hello.h>
#include <utils/sockets/sockets.h>
#include <cargarConfig/cargarConfig.h>
#include <string.h>
#include <utils/iniciar/iniciar.h>
#include <utils/paquetes/paquetes.h>
#include <utils/handshake/handshake.h>

t_config* ioConfig = NULL;
configValor valoresIo;
char* identificador = NULL;

//Uso: ./io [Config] [Identificador]
int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Faltan parametros\n");
        return EXIT_FAILURE;
    }

    identificador = argv[2];

    ioConfig = iniciarConfig(argv[1]);
    cargarConfig();

    t_log* loggerIo = iniciarLog("io.log", "LogIO", valoresIo.log_level);
    log_info(loggerIo, "## IO iniciado correctamente");

    int socket_scheduler = iniciar_cliente(valoresIo.ipScheduler, valoresIo.puertoScheduler);\
    log_info(loggerIo, "## Conectado a Kernel Scheduler");

    //No se que mandar de handshake seguro argv y un identificador char*
    mandarHandshakeString(socket_scheduler, identificador, IO_HANDSHAKE);
    
}

