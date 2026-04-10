#include <utils/hello.h>
#include <utils/sockets/sockets.h>
#include <cargarConfig/cargarConfig.h>
#include <string.h>
#include <utils/iniciar/iniciar.h>
#include <utils/paquetes/paquetes.h>

t_config* ioConfig = NULL;
configValor valoresIo;

int main(int argc, char* argv[]) {
    size_t aux_bytes;

    int32_t handshake = 1;
    int32_t handshake_result = 0;

    saludar("Hola desde io!");
    ioConfig = iniciarConfig("io.config");
    cargarConfig();

    t_log* loggerIo = iniciarLog("io.log", "LogIO", valoresIo.log_level);
    log_info(loggerIo, "## IO iniciado correctamente");

    int socketScheduler = iniciar_cliente(valoresIo.ipScheduler, valoresIo.puertoScheduler);
    
    if(socketScheduler == NULL){
        log_error(loggerIo, "## No se pudo conectar al Kernel Scheduler");
        exit(EXIT_FAILURE);
    }
    
    log_info(loggerIo, "## Conectado a Kernel Scheduler");

    /*

    aux_bytes = send(socketScheduler, &handshake, sizeof(int32_t), 0);
    aux_bytes = recv(socketScheduler, &handshake_result, sizeof(int32_t), MSG_WAITALL);

    if (handshake_result) {
        log_info(loggerIo, "Conexion correcta");
    } else {
        log_error(loggerIo, "Conexion fallida");
    }
    
    */

    
    t_opcode handIo = IO_HANDSHAKE;
    t_handshake handshakeConKS;
    handshakeConKS.modulo = IO;
    handshakeConKS.id = 1;
    int resultado;

    t_paquete* paqueteHandshakeKS = crear_paquete(handIo);
    t_buffer* bufferPaquete;
    adherir_buffer(paqueteHandshakeKS, sizeof(t_modulos)+sizeof(int32_t));
    agregar_a_buffer(bufferPaquete, &(handshakeConKS),sizeof(t_handshake));
    serializar_paquete(paqueteHandshakeKS, sizeof(paqueteHandshakeKS));
    enviar_paquete(paqueteHandshakeKS, socketScheduler);

    aux_bytes = recv(socketScheduler, &resultado, sizeof(t_handshake), MSG_WAITALL);
    
    if(resultado == 0){
        log_info(loggerIo, "Handshake con KS exitoso");
    }
}

