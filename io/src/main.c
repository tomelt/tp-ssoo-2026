#include <utils/hello.h>
#include <utils/sockets/sockets.h>
#include <cargarConfig/cargarConfig.h>
#include <string.h>
#include <utils/iniciar/iniciar.h>

t_config* ioConfig = NULL;
configValor valoresIo;

int main(int argc, char* argv[]) {
    saludar("Hola desde io!");
    
    ioConfig = iniciarConfig("io.config");
    cargarConfig();

    t_log* loggerIo = iniciarLog("io.log", "LogIO", valoresIo.log_level);
    log_info(loggerIo, "## IO iniciado correctamente \n");

    int socketScheduler = iniciar_cliente(valoresIo.ipScheduler, valoresIo.puertoScheduler);

    handshake_cliente(socketScheduler, loggerIo);
}

