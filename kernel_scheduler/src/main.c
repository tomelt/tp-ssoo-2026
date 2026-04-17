#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>

t_config* schedulerConfig;
configValor valoresScheduler;

int main(int argc, char* argv[]) {

	schedulerConfig = iniciarConfig("kernelScheduler.config");
    copiarConfig();

	t_log* loggerScheduler = iniciarLog("kernel_scheduler.log", "LogKernelScheduler", valoresScheduler.log_level);
    log_info(loggerScheduler, "## Kernel Scheduler iniciado correctamente \n");

	//HANDSHAKE CON KERNEL MEMORY

	int socket_memoria = iniciar_cliente(valoresScheduler.ipMemoria, valoresScheduler.puertoMemoria);

	handshake_cliente(socket_memoria, loggerScheduler);

	//HANDSHAKE CON IO

	int socketServidorScherduler = iniciar_server(valoresScheduler.puertoScheduler);


	while(1){
		int socket_cliente = esperar_cliente(loggerScheduler, "Kernel Scheduler", socketServidorScherduler);

		handshake_server(socket_cliente, loggerScheduler);
	}


	return 0;
}



