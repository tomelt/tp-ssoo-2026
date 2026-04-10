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
	size_t aux_bytes;

	int32_t handshake_client = 1;
	int32_t handshake_client_result;

	schedulerConfig = iniciarConfig("kernelScheduler.config");
    copiarConfig();

	t_log* loggerScheduler = iniciarLog("kernel_scheduler.log", "LogKernelScheduler", valoresScheduler.log_level);
    log_info(loggerScheduler, "## Kernel Scheduler iniciado correctamente");

	//HANDSHAKE CON KERNEL MEMORY

	int socket_memoria = iniciar_cliente(valoresScheduler.ipMemoria, valoresScheduler.puertoMemoria);

	aux_bytes = send(socket_memoria, &handshake_client, sizeof(int32_t), 0);
	aux_bytes = recv(socket_memoria, &handshake_client_result, sizeof(int32_t), MSG_WAITALL);

	if (handshake_client_result) {
		log_info(loggerScheduler, "Conexion correcta");
	} else {
		log_info(loggerScheduler, "Conexion fallida");
	}

	//HANDSHAKE CON IO

	int socketServidorScherduler = iniciar_server(valoresScheduler.puertoScheduler);

	/*
	while(1){
		int32_t handshake = 0;
		int32_t result_ok = 1;
		int32_t result_error = 0;

		int socket_cliente = esperar_cliente(loggerScheduler, "Kernel Scheduler", socketServidorScherduler);

		aux_bytes = recv(socket_cliente, &handshake, sizeof(int32_t), MSG_WAITALL);

		if (handshake == 1) {
			aux_bytes = send(socket_cliente, &result_ok, sizeof(int32_t), 0);
		} else {
			aux_bytes = send(socket_cliente, &result_error, sizeof(int32_t), 0);
		}
	}
	*/

	while(1){
		t_handshake handshakeRecibido;
		
		int socket_cliente = esperar_cliente(loggerScheduler, "Kernel Scheduler", socketServidorScherduler);

		deserializar_paquete(socket_cliente, loggerScheduler);

		// aux_bytes = recv(socket_cliente, &(handshakeRecibido.modulo), sizeof(t_modulos), MSG_WAITALL);
		// aux_bytes = recv(socket_cliente, &(handshakeRecibido.pid), sizeof(int32_t), MSG_WAITALL);
		
	}

	

	return 0;
}



