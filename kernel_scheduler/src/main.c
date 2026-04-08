#include <utils/hello.h>
#include<commons/log.h>
#include<commons/config.h>
#include<utils/sockets/sockets.h>

int main(int argc, char* argv[]) {
    //saludar("kernel_scheduler");

    logger = iniciar_logger();

    t_config* config = iniciar_config();

	char* puerto = config_get_string_value(config, "PUERTO_SCHEDULER");

    log_info(logger, "PUERTO de la config %s ", puerto);

	int kernel_scheduler_server = iniciar_servidor(puerto);

	log_info(logger, "KERNEL listo para recibir al IO");
	int kernel_scheduler_cliente = esperar_cliente(kernel_scheduler_server);

	t_list* lista;
	while (1) {
		int cod_op = recibir_operacion(kernel_scheduler_cliente);
		switch (cod_op) {
		case MENSAJE:
			recibir_mensaje(kernel_scheduler_cliente);
			break;
		/*case PAQUETE:
			lista = recibir_paquete(cliente_fd);
			log_info(logger, "Me llegaron los siguientes valores:\n");              // PAQUETES
			list_iterate(lista, (void*) iterator);
			break;*/
		case -1:
			log_error(logger, "el IO se desconecto. Terminando KERNEL");
			return EXIT_FAILURE;
		default:
			log_warning(logger,"Operacion desconocida. No quieras meter la pata");
			break;
		}
	}
	return EXIT_SUCCESS;
}

void iterator(char* value) {
	log_info(logger,"%s", value);
    return 0;
}



t_log* iniciar_logger(void)
{
	t_log* nuevo_logger = log_create("kernel.log", "KERNELSCHEDULER_LOGGER", 1, LOG_LEVEL_DEBUG) ;

	if(nuevo_logger == NULL){
		perror("error con el log");
		exit(EXIT_FAILURE);
	}

	return nuevo_logger ;
}

t_config* iniciar_config(void)
{
	t_config* nuevo_config = config_create("kernelScheduler.config");

	if(nuevo_config == NULL){
		perror("error con el config");
		exit(EXIT_FAILURE);
	}

	return nuevo_config;
}
