#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>
#include <utils/paquetes/paquetes.h>
#include <utils/paquetes/buffer/buffer.h>
#include <utils/paquetes/serializar/serializar.h>
#include <atenderCliente/atenderCliente.h>
#include <pthread.h>

t_config* memoriaConfig = NULL;
configValor valoresMemory;

//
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

    int socketServidorMemoria = iniciar_server(valoresMemory.puertoMemoria);



    while(1){
        int socket_cliente = esperar_cliente(loggerMemory, "Kernel Memory", socketServidorMemoria);
        //DEBERIA COMPROBAR O TIRAR UN LOG SI SOCKET_CLIENTE DEVUELVE -1?
        //TODO HILOS
        pthread_t hiloCliete;
        argsCliente* args = paqueteHilo(loggerMemory, socket_cliente);

        pthread_create(&hiloCliete, NULL, hilo_atender_cliente, (void*)args);
        pthread_detach(hiloCliete);
        atenderClienteMemoria(socket_cliente, loggerMemory);
    }



    return 0;
}


