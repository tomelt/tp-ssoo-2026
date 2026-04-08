#include "./iniciar.h"


t_log* iniciarLog(char* modulo, char* archivo, char* nombre,t_log_level nivelDeLog){
    t_log* logger = log_create(archivo, nombre, true, nivelDeLog);

    if(logger ==  NULL){
        perror("Fallo en %s logger: no se pudo crear", modulo);
        exit(EXIT_FAILURE);
    }

    return logger;
}

t_config* iniciarConfig(char* modulo, char* path){
    t_config* config;
    config = config_create(path);

    if(config == NULL){
        perror("Fallo en %s config: no se pudo crear");
        exit(EXIT_FAILURE);
    }

    return config;
}

void liberarRecursos(int socket, t_config* config, t_log* logger){
    liberarConexion(socket);
    config_destroy(config);
    log_destroy(logger);
}

void liberarConexion(int socket){
    close(socket);
}

