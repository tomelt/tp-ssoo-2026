#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>
#include <utils/paquetes/paquetes.h>
#include <atenderCliente/atenderCliente.h>
#include <utils/hilos/hilos.h>
#include <pthread.h>
#include <instrucciones/instrucciones.h>
#include <contexto/contexto.h>

t_config* memoriaConfig;
configValor valoresMemory;

int main(int argc, char* argv[]) {
    if (argc < 2)
    {
      printf("Faltan parametros\n");
      return EXIT_FAILURE;
    }
    memoriaConfig = iniciarConfig(argv[1]);
    copiarConfig();

    t_log* loggerMemory = iniciarLog("kernelMemory.log", "LogKernelMemory", valoresMemory.log_level);
    log_info(loggerMemory, "## Kernel Memory iniciado correctamente \n");

    iniciar_contextos();
    iniciar_instrucciones();

    int socketServidorMemoria = iniciar_server(valoresMemory.puertoMemoria);

    while(1){
        int socket_cliente = esperar_cliente(loggerMemory, "Kernel Memory", socketServidorMemoria);

        
        argsCliente* args = paqueteHilo(loggerMemory, socket_cliente);
        pthread_t hiloCliente;
        pthread_create(&hiloCliente, NULL, atenderClienteMemoria, (void*)args);
        pthread_detach(hiloCliente);
    }

    /*
    
    En algun lado vamos a tener que liberar estos recursos
    
    log_destroy(loggerMemory);
    config_destroy(memoriaConfig);
    free(valoresMemory);*/

    return 0;
}


