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


    saludar("Hola desde io!");
    
    ioConfig = iniciarConfig("io.config");
    cargarConfig();

    t_log* loggerIo = iniciarLog("io.log", "LogIO", valoresIo.log_level);
    log_info(loggerIo, "## IO iniciado correctamente \n");

    int socketScheduler = iniciar_cliente(valoresIo.ipScheduler, valoresIo.puertoScheduler);
    
    if(socketScheduler == -1){
        log_error(loggerIo, "## No se pudo conectar al Kernel Scheduler \n");
        exit(EXIT_FAILURE);
    }
    
    log_info(loggerIo, "## Conectado a Kernel Scheduler \n");



    t_opcode opcode_recibido;
    t_handshake respuestaHandshake;

    enviar_handshake(socketScheduler, IO_HANDSHAKE, IO, 1);
    log_info(loggerIo, "Handshake enviado a Kernel Scheduler. Modulo: %s - ID: %d \n",
            nombre_modulo(IO), 1);

    respuestaHandshake = recibir_handshake(socketScheduler, loggerIo, &opcode_recibido);


    if(opcode_recibido == KS_HANDSHAKE && respuestaHandshake.modulo == KERNEL_SCHEDULER){
        log_info(loggerIo, "Handshake exitoso con %s \n",
                nombre_modulo(respuestaHandshake.modulo));
    } else {
        log_error(loggerIo, "Handshake fallido con Kernel Scheduler \n");
    }
}

