#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <handshake/handshake.h>
#include <utils/sockets/sockets.h>
#include <swap/swap.h>
#include <atenderCliente/atenderCliente.h>



t_config* swapConfig=NULL;

configValor valoresSwap;

int main(int argc,char* argv[]){

    if(argc<2){
        printf("Faltan parametros\n");
        return EXIT_FAILURE;
    }

    swapConfig = iniciarConfig(argv[1]);

    copiarConfig();

    t_log* loggerSwap = iniciarLog("swap.log", "LogSwap", valoresSwap->log_level);
    log_info(loggerSwap, "## SWAP iniciado correctamente");

    int socket_memory = iniciar_cliente(valoresSwap->ipMemoria, valoresSwap->puertoMemoria);

    return EXIT_SUCCESS;
}