#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>
#include <utils/paquetes/paquetes.h>

t_config* schedulerConfig;
configValor valoresScheduler;

int main(int argc, char* argv[]) {

	schedulerConfig = iniciarConfig("kernelScheduler.config");
    copiarConfig();

	t_log* loggerScheduler = iniciarLog("kernel_scheduler.log", "LogKernelScheduler", valoresScheduler.log_level);
    log_info(loggerScheduler, "## Kernel Scheduler iniciado correctamente");


	//int socket_memoria = iniciar_cliente(valoresScheduler.ipMemoria, valoresScheduler.puertoMemoria);

	int socketServidorScherduler = iniciar_server(valoresScheduler.puertoScheduler);

	while(1){
		int socket_cliente = 0;
		t_paquete* paqueteRecibido;
		while(socket_cliente == 0){
			socket_cliente = esperar_cliente(loggerScheduler, "Kernel Scheduler", socketServidorScherduler);
		}
		deserializar_paquete(paqueteRecibido, socket_cliente);
	}
	return 0;
}



