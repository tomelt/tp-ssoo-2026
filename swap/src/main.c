#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/handshake/handshake.h>

t_config* swapConfig = NULL;
configValor valoresSwap;

//DEBERIA USAR ARGV para que me pasen el tamano_memoria??
int main(int argc, char* argv[]) {
    if (argc < 2)
    {
      printf ("Faltan parametros\n");
      return EXIT_FAILURE;
    }
    swapConfig = iniciarConfig(argv[1]);
    copiarConfig();

    t_log* loggerSwap = iniciarLog("swap.log", "LogSwap", valoresSwap.log_level);
    log_info(loggerSwap, "## SWAP iniciado correctamente");
   

    int socket_memory = iniciar_cliente(valoresSwap.ipMemoria, valoresSwap.puertoMemoria);

    mandarHandshakeMasDeUnParametro(socket_memory, valoresSwap.blockSize, valoresSwap.swapFileSize,SWAP_HANDSHAKE);
    resultadoHandshake(socket_memory, "Kernel Memory",loggerSwap);
    log_info (loggerSwap, "## Conectado a Kernel Memory");
    
    return 0;
}
