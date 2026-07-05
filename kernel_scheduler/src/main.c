#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>
#include <utils/paquetes/paquetes.h>
#include <handshake/handshake.h>
#include <utils/hilos/hilos.h>
#include <atenderCliente/atenderCliente.h>
#include <planif_largo_plazo/planif_largo_plazo.h>
#include <planif_corto_plazo/planif_corto_plazo.h>
#include <planificacion/planificacion.h>
#include <atenderCliente/atenderCliente.h>
#include <memory_kernel/memory_kernel.h>

t_config* schedulerConfig;
int socket_memoria;
configValor valoresScheduler;
t_log* loggerScheduler; //la hacemos global

//Uso: ./kernel_scheduler [Config] [Path_Inicial]
int main(int argc, char* argv[]) {
	if (argc < 3)
    {
      printf("Uso: ./kernel_scheduler [Config] [Path_Inicial]\n");
      return EXIT_FAILURE;
    }


	//CONFIG Y LOG
	schedulerConfig = iniciarConfig(argv[1]);
    copiarConfig();
	loggerScheduler = iniciarLog("kernel_scheduler.log", 
								"LogKernelScheduler",
								valoresScheduler.log_level);
    log_info(loggerScheduler, "## Kernel Scheduler iniciado correctamente");


	//INICIAR ESTRUCTURAS
	iniciar_estruct_planif();
	iniciar_semaforos_planif();
	cargar_algoritmo_planificacion();


	//CONEXION KERNEL MEMORY
	socket_memoria = iniciar_cliente(valoresScheduler.ipMemoria, 
										valoresScheduler.puertoMemoria);	
	mandarHandshakeSCH(socket_memoria);
	resultadoHandshake(socket_memoria, "KERNEL MEMORY", loggerScheduler);
	log_info (loggerScheduler, "## Conectado a Kernel Memory");

	pthread_t hilo_notificaciones_memory;
	pthread_create(&hilo_notificaciones_memory, NULL, escuchar_notificaciones_memory, NULL);
	pthread_detach(hilo_notificaciones_memory);


	//CREAR Y PONER PROCESO INICIAL EN NEW
	int socketServidorScherduler = iniciar_server(valoresScheduler.puertoScheduler);

	iniciar_planif_largo_plazo();
	iniciar_planif_corto_plazo();
	
	t_proceso* proceso_inicial = crear_proceso(0, argv[2]); // antes de server?
	encolar_en_new(proceso_inicial);

	//TODO se vuelve servidor y conecta con la cpu ES UN QUILOMBO por los procesos


	while(1){
		int socket_cliente = esperar_cliente (loggerScheduler, "Kernel Scheduler", socketServidorScherduler);
		if (socket_cliente == -1) continue; //Si no hay cliente vuelve al while al principio y espera otro

		argsCliente* args = paqueteHilo(loggerScheduler, socket_cliente);
    	pthread_t hiloCliente;
    	pthread_create(&hiloCliente, NULL, hilo_atender_cliente, (void*)args);
    	pthread_detach(hiloCliente);
	}
	
	//liberar_memoria_planif();


	return 0;
}

