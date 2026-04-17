#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>


int main(int argc, char* argv[]) {
	t_config* schedulerConfig = NULL;
	configValor* valoresScheduler = malloc(sizeof(configValor));

	schedulerConfig = iniciarConfig("kernelScheduler.config");
    copiarConfig(schedulerConfig, valoresScheduler);

	t_log* loggerScheduler = iniciarLog("kernel_scheduler.log", "LogKernelScheduler", valoresScheduler->log_level);
    log_info(loggerScheduler, "## Kernel Scheduler iniciado correctamente \n");

	//HANDSHAKE CON KERNEL MEMORY

	int socket_memoria = iniciar_cliente(valoresScheduler->ipMemoria, valoresScheduler->puertoMemoria);

	handshake_cliente(socket_memoria, loggerScheduler);

	//HANDSHAKE CON IO

	int socketServidorScheduler = iniciar_server(valoresScheduler->puertoScheduler);


	while(1){
		int socket_cliente = esperar_cliente(loggerScheduler, "Kernel Scheduler", socketServidorScheduler);

		handshake_server(socket_cliente, loggerScheduler);
	}


	return 0;
}



