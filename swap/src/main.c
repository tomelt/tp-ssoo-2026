#include <errno.h>
#include <commons/error.h>
#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/handshake/handshake.h>
#include <handshake/handshake.h>
#include <utils/sockets/sockets.h>


//DEBERIA USAR ARGV para que me pasen el tamano_memoria??
int main(int argc, char* argv[]) {
  if (argc < 2) {
    printf ("Faltan parametros\n");
    return EXIT_FAILURE;
  }

  t_config* swapConfig = iniciarConfig(argv[1]);
  configValor *valoresSwap = copiarConfig(swapConfig);
  t_log* loggerSwap = iniciarLog("swap.log", "LogSwap", valoresSwap->log_level);
  
  log_info(loggerSwap, "## SWAP iniciado correctamente");
  
  int socket_memory = iniciar_cliente(valoresSwap->ipMemoria, valoresSwap->puertoMemoria);
  mandarHandshakeSWAP(socket_memory, loggerSwap, valoresSwap->blockSize, valoresSwap->swapFileSize);
  log_info (loggerSwap, "## Conectado a Kernel Memory");
  
  return 0;
}
