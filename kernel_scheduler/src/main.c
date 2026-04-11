#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>
#include <utils/paquetes/paquetes.h>
#include <utils/handshake/handshake.h>

t_config* schedulerConfig;
configValor valoresScheduler;

//Uso: ./kernel_scheduler [Config] [Path_Inicial]
int main(int argc, char* argv[]) {
	if (argc < 3)
    {
      printf("Faltan parametros\n");
      return EXIT_FAILURE;
    }

	schedulerConfig = iniciarConfig(argv[1]);
    copiarConfig();

	t_log* loggerScheduler = iniciarLog("kernel_scheduler.log", "LogKernelScheduler", valoresScheduler.log_level);
    log_info(loggerScheduler, "## Kernel Scheduler iniciado correctamente");


	int socket_memoria = iniciar_cliente(valoresScheduler.ipMemoria, valoresScheduler.puertoMemoria);	
	mandarHandshakeVacio(socket_memoria, KS_HANDSHAKE);
    resultadoHandshake(socket_memoria, "KERNEL MEMORY", loggerScheduler);
	log_info (loggerScheduler, "## Conectado a Kernel Memory");

	int socketServidorScherduler = iniciar_server(valoresScheduler.puertoScheduler);

	//TODO se vuelve servidor y conecta con la cpu ES UN QUILOMBO por los procesos

	
	while(1){
		int socket_cliente = esperar_cliente (loggerScheduler, "Kernel Scheduler", socketServidorScherduler);
		//aca atiendo al cliente con hilos
	}
	return 0;
}



