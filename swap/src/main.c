#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <handshake/handshake.h>
#include <utils/sockets/sockets.h>
#include <swap/swap.h>
#include <atenderCliente/atenderCliente.h>



t_config* swapConfig=NULL;

configValor valoresSwap;

uint32_t memoryDelay;



int main(int argc,char* argv[]){

    if(argc<2){
        printf("Faltan parametros\n");
        return EXIT_FAILURE;
    }

    swapConfig = iniciarConfig(argv[1]);

    copiarConfig();

    t_log* loggerSwap = iniciarLog("swap.log", "LogSwap", valoresSwap.log_level);

    log_info(loggerSwap, "## SWAP iniciado correctamente");

    inicializar_swap();

    int socketKernelMemory = iniciar_cliente(valoresSwap.ipMemoria, valoresSwap.puertoMemoria);

    if(socketKernelMemory==-1){
        log_error(loggerSwap, "No pudo conectarse con Kernel Memory");
        return EXIT_FAILURE;
    }

    mandarHandshakeSWAP(socketKernelMemory, loggerSwap, valoresSwap.blockSize, valoresSwap.swapFileSize);
    log_info(loggerSwap, "## Conectado a Kernel Memory");

    while(1){
        atenderKernelMemory(socketKernelMemory, loggerSwap);
    }

    destruir_swap();
    log_destroy(loggerSwap);
    config_destroy(swapConfig);

    return EXIT_SUCCESS;
}