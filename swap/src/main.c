#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>

t_config* swapConfig = NULL;
configValor valoresSwap;

int main(int argc, char* argv[]) {
    saludar("swap");
    swapConfig = iniciarConfig("swap.config");
    copiarConfig();

    t_log* loggerSwap = iniciarLog("swap.log", "LogSwap", valoresSwap.log_level);
    log_info(loggerStick, "## MEMORY STICK iniciado correctamente");
   

    int socket_memory = iniciar_cliente(valoresSwap.ipMemoria, valoresSwap.puertoMemoria);

    
    return 0;
}
