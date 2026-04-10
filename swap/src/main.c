#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>

t_config* swapConfig = NULL;
configValor valoresSwap;

int main(int argc, char* argv[]) {
    size_t aux_bytes;
    int32_t handshake = 1;
    int32_t handshake_result = 0;

    saludar("swap");
    swapConfig = iniciarConfig("swap.config");
    copiarConfig();

    t_log* loggerSwap = iniciarLog("swap.log", "LogSwap", valoresSwap.log_level);
    log_info(loggerSwap, "## SWAP iniciado correctamente");
   

    int socket_memory = iniciar_cliente(valoresSwap.ipMemoria, valoresSwap.puertoMemoria);

    aux_bytes = send(socket_memory, &handshake, sizeof(int32_t), 0);
    aux_bytes = recv(socket_memory, &handshake_result, sizeof(int32_t), MSG_WAITALL);

    if (handshake_result) {
        log_info(loggerSwap, "Conexion correcta");
    } else {
        log_error(loggerSwap, "Conexion incorrecta");
    }

    
    return 0;
}
