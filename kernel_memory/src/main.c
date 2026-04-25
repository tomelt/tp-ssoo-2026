#include <errno.h>
#include <commons/error.h>
#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>
#include <utils/paquetes/paquetes.h>
#include <atenderCliente/atenderCliente.h>
#include <utils/hilos/hilos.h>
#include <pthread.h>


//
int main(int argc, char* argv[]) {
    if (argc < 2) {
        errno = 22;
        error_show("Faltan parametros");
        abort();
    }

    t_config* memoriaConfig = iniciarConfig(argv[1]);
    configValor *valoresMemory = copiarConfig(memoriaConfig);
    t_log* loggerMemory = iniciarLog("kernelMemory.log", "LogKernelMemory", valoresMemory->log_level);
    
    log_info(loggerMemory, "## Kernel Memory iniciado correctamente");

    int socketServidorMemoria = iniciar_server(valoresMemory->puertoMemoria);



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



    return 0;
}


