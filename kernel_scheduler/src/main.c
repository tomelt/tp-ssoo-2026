#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>
#include <utils/paquetes/paquetes.h>

t_config* schedulerConfig;
configValor valoresScheduler;

typedef enum {
	NEW,
	READY,
	SUSP_READY,
	EXEC,
	BLOCK,
	SUSP_BLOCK,
	EXIT
} t_estado_proc;

int main(int argc, char* argv[]) {

	schedulerConfig = iniciarConfig("kernelScheduler.config");
    copiarConfig();

	t_log* loggerScheduler = iniciarLog("kernel_scheduler.log", "LogKernelScheduler", valoresScheduler.log_level);
    log_info(loggerScheduler, "## Kernel Scheduler iniciado correctamente \n");

	//HANDSHAKE CON KERNEL MEMORY



	int socket_memoria = iniciar_cliente(valoresScheduler.ipMemoria, valoresScheduler.puertoMemoria);

	t_opcode opcode_recibido_memoria;
	t_handshake respuestaMemoria;


	enviar_handshake(socket_memoria, KS_HANDSHAKE, KERNEL_SCHEDULER, 1);
	log_info(loggerScheduler, "Handshake enviado a Kernel Memory. Modulo: %s - ID: %d \n",
			nombre_modulo(KERNEL_SCHEDULER), 1);


	respuestaMemoria = recibir_handshake(socket_memoria, loggerScheduler, &opcode_recibido_memoria);

	if(opcode_recibido_memoria == KM_HANDSHAKE && respuestaMemoria.modulo == KERNEL_MEMORY){
		log_info(loggerScheduler, "Handshake exitoso con %s \n",
				nombre_modulo(respuestaMemoria.modulo));
	} else {
		log_error(loggerScheduler, "Handshake fallido con Kernel Memory \n");
	}


	//HANDSHAKE CON IO

	int socketServidorScherduler = iniciar_server(valoresScheduler.puertoScheduler);


	while(1){
		t_opcode opcode_recibido_cliente;
		t_handshake handshakeCliente;

		int socket_cliente = esperar_cliente(loggerScheduler, "Kernel Scheduler", socketServidorScherduler);

		handshakeCliente = recibir_handshake(socket_cliente, loggerScheduler, &opcode_recibido_cliente);

		if(opcode_recibido_cliente == IO_HANDSHAKE && handshakeCliente.modulo == IO){
			log_info(loggerScheduler, "Handshake exitoso con %s \n",
					nombre_modulo(handshakeCliente.modulo));

			enviar_handshake(socket_cliente, KS_HANDSHAKE, KERNEL_SCHEDULER, 1);
			log_info(loggerScheduler, "Respuesta de handshake enviada. Modulo: %s - ID: %d \n",
					nombre_modulo(KERNEL_SCHEDULER), 1);

			log_info(loggerScheduler, "Handshake exitoso con %s",
					nombre_modulo(handshakeCliente.modulo));
		} else {
			log_error(loggerScheduler, "Handshake fallido: se esperaba IO \n");
		}
	}


	return 0;
}



