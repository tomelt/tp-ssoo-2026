#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <utils/sockets/sockets.h>
#include <utils/paquetes/paquetes.h>
#include <utils/handshake/handshake.h>
#include <cargarConfig/cargarConfig.h>
#include <handshake/handshake.h>
#include <atenderKernel/atenderKernel.h>
#include <string.h>

t_config* ioConfig = NULL;
configValor valoresIo;

//Uso: ./io [Archivo Config] [Tipo]
int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Uso: ./io [Archivo Config] [Tipo]\n");
        return EXIT_FAILURE;
    }

    char* tipo = argv[2];

    if (strcmp(tipo, "SLEEP") != 0 && strcmp(tipo, "STDIN") != 0 && strcmp(tipo, "STDOUT") != 0) {
        printf("Tipo de IO invalido. Usar SLEEP, STDIN o STDOUT.\n");
        return EXIT_FAILURE;
    }

    ioConfig = iniciarConfig(argv[1]);
    cargarConfig();

    char nombre_log[32];
    snprintf(nombre_log, sizeof(nombre_log), "io_%s.log", tipo);

    t_log* loggerIo = iniciarLog(nombre_log, "LogIO", valoresIo.log_level);
    log_info(loggerIo, "## IO %s iniciada correctamente", tipo);

    int socket_kernel = iniciar_cliente(valoresIo.ipScheduler, valoresIo.puertoScheduler);

    mandarHandshakeIO(socket_kernel, tipo);
    resultadoHandshake(socket_kernel, "KERNEL SCHEDULER", loggerIo);
    log_info(loggerIo, "## Conectado a Kernel Scheduler");

    atenderKernel(socket_kernel, loggerIo);

    liberarRecursos(socket_kernel, ioConfig, loggerIo);
    return 0;
}

