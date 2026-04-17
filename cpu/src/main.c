#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>

int main(int argc, char* argv[]) {
    t_config* cpuConfig = NULL;
    configValor* valoresCpu = malloc(sizeof(configValor));

    saludar("cpu");
    cpuConfig = iniciarConfig("cpu.config");
    copiarConfig(cpuConfig, valoresCpu);

    t_log * loggerCpu = iniciarLog("cpu.log", "LogCpu", valoresCpu->log_level);
    log_info(loggerCpu, "## CPU iniciado correctamente");


    int socket_scheduler = iniciar_cliente(valoresCpu->ipScheduler, valoresCpu->puertoScheduler);

    handshake_cliente(socket_scheduler, loggerCpu);

    int socket_memoria = iniciar_cliente(valoresCpu->ipMemoria, valoresCpu->puertoMemoria);

    handshake_cliente(socket_memoria, loggerCpu);

    int socket_kernel_memory = iniciar_cliente(valoresCpu->ip_kernel_memory, valoresCpu->puerto_kernel_memory);

    handshake_cliente(socket_kernel_memory, loggerCpu);

    return 0;
}
