#include <utils/hello.h>
#include <utils/sockets/sockets.h>
#include <string.h>
#include <readline/readline.h>

t_config* ioConfig;

int main(int argc, char* argv[]) {
    //saludar("io");

//2
	int conexion;
	char* ip;
	char* puerto;
	//char* valor;
    char* log_level;

	t_log* logger;
	t_config* config;

	/* ---------------- LOGGING ---------------- */

	logger = iniciar_logger();

	log_info(logger, "Hola! soy el IO");


	/* ---------------- ARCHIVOS DE CONFIGURACION ---------------- */

	config = iniciar_config();

	log_level = config_get_string_value(config, "LOG_LEVEL");   //////////// VALOR
    ip = config_get_string_value(config, "IP_SCHEDULER");
	puerto = config_get_string_value(config, "PUERTO_SCHEDULER");


	log_info(logger, "IP de la config %s ", ip);
    log_info(logger, "PUERTO de la config %s ", puerto);




	/* ---------------- LEER DE CONSOLA ---------------- */

	leer_consola(logger); 



	/*---------------------------------------------------PARTE 3-------------------------------------------------------------*/

	conexion = crear_conexion(ip, puerto);

	// Enviamos al servidor el valor de CLAVE como mensaje
	//enviar_mensaje(valor, conexion);                      // ENVIAR VALOR

	// Armamos y enviamos el paquete                        // PAQUETES
	//paquete(conexion);

	terminar_programa(conexion, logger, config);

	/*---------------------------------------------------PARTE 5-------------------------------------------------------------*/
	printf("\n IO CERRADO \n ");
}

t_log* iniciar_logger(void)
{
	t_log* nuevo_logger = log_create("io.log", "IOLOGGER", 1, LOG_LEVEL_INFO) ;

	if(nuevo_logger == NULL){
		perror("error con el log");
		exit(EXIT_FAILURE);
	}

	return nuevo_logger ;
}

t_config* iniciar_config(void)
{
	t_config* nuevo_config = config_create("io.config");

	if(nuevo_config == NULL){
		perror("error con el config");
		exit(EXIT_FAILURE);
	}

	return nuevo_config;
}



void leer_consola(t_log* logger)
{
	char* leido;

	leido = readline("> ");
	log_info(logger, ">> %s", leido);




	while(strcmp(leido, "") != 0){
		free(leido);
		leido = readline("> ");
		log_info(logger, ">> %s", leido);
		

	}

	free(leido);

}



// PAQUETES


/*
void paquete(int conexion)
{
	// Ahora toca lo divertido!
	char* leido = NULL;
	t_paquete* paquete = crear_paquete();

	// Leemos y esta vez agregamos las lineas al paquete
		leido = readline("> ");
		while(strcmp(leido, "") != 0){
		agregar_a_paquete(paquete, leido, strlen(leido) + 1); // +1 por \0 !!!!!!!!!!!!!!!!
		free(leido);
		leido = readline("> ");
		

	}


	
	// ¡No te olvides de liberar las líneas y el paquete antes de regresar!
	free(leido);


	// ENVIAR PAQUETE

	enviar_paquete(paquete, conexion);


	// ELIMINAR PAQUETE

	eliminar_paquete(paquete);

}
*/


void terminar_programa(int conexion, t_log* logger, t_config* config)
{
	log_destroy(logger);
	config_destroy(config);


	liberar_conexion(conexion);
    
    saludar("io");


    return 0;
}

