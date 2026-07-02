#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>
#include <utils/paquetes/paquetes.h>
#include <atenderCliente/atenderCliente.h>
#include <utils/hilos/hilos.h>
#include <instrucciones/instrucciones.h>
#include <segmentacion/segmentacion.h>
#include <administracion/administracion.h>
#include <pthread.h>


t_config* memoriaConfig = NULL;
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
    log_info(loggerMemory, "## Kernel Memory iniciado correctamente");

    iniciar_contextos();
    iniciar_instrucciones();
    iniciar_estructuras_administracion();
    iniciar_segmentacion();

    int socketServidorMemoria = iniciar_server(valoresMemory.puertoMemoria);

    while(1){
        int socket_cliente = esperar_cliente(loggerMemory, "Kernel Memory", socketServidorMemoria);
        //DEBERIA COMPROBAR O TIRAR UN LOG SI SOCKET_CLIENTE DEVUELVE -1?
        //TODO HILOS
        if (socket_cliente == -1) continue;

        
        argsCliente* args = paqueteHilo(loggerMemory, socket_cliente);
        pthread_t hiloCliente;
        pthread_create(&hiloCliente, NULL, hilo_atender_cliente, (void*)args);
        pthread_detach(hiloCliente);
    }

    /*
    
    En algun lado vamos a tener que liberar estos recursos
    
    log_destroy(loggerMemory);
    config_destroy(memoriaConfig);
    free(valoresMemory);*/

    return 0;
}


