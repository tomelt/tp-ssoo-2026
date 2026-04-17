#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>


int main(int argc, char* argv[]) {
    t_config* swapConfig = NULL;
    configValor* valoresSwap = malloc(sizeof(configValor));

    saludar("swap");
    swapConfig = iniciarConfig("swap.config");
    copiarConfig(swapConfig, valoresSwap);

    t_log* loggerSwap = iniciarLog("swap.log", "LogSwap", valoresSwap->log_level);
    log_info(loggerSwap, "## SWAP iniciado correctamente");
   

    int socket_memory = iniciar_cliente(valoresSwap->ipMemoria, valoresSwap->puertoMemoria);

    handshake_cliente(socket_memory, loggerSwap);
    
    return 0;
}
