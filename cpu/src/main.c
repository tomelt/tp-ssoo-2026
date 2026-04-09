#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>

t_config* cpuConfig = NULL;
configValor valoresCpu;

int main(int argc, char* argv[]) {
    saludar("cpu");

    cpuConfig = iniciarConfig("cpu.config");
    copiarConfig();

    t_log * loggerCpu = iniciarLog("cpu.log", "LogCpu", valoresCpu.log_level);
    log_info(loggerCpu, "## CPU iniciado correctamente");


    int socket_scheduler = iniciar_cliente(valoresCpu.ipScheduler, valoresCpu.puertoScheduler);

    int socket_memoria = iniciar_cliente(valoresCpu.ipMemoria, valoresCpu.puertoMemoria);

    


    


    return 0;
}
