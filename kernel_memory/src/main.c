#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>
#include <utils/paquetes/paquetes.h>


t_config* memoriaConfig = NULL;
configValor valoresMemory;

int main(int argc, char* argv[]) {
    saludar("kernel_memory");
    memoriaConfig = iniciarConfig("memory.config");
    copiarConfig();

    t_log* loggerMemory = iniciarLog("kernelMemory.log", "LogKernelMemory", valoresMemory.log_level);
    log_info(loggerMemory, "## Kernel Memory iniciado correctamente \n");

    int socketServidorMemoria = iniciar_server(valoresMemory.puertoMemoria);



    while(1){
        t_opcode opcode_recibido_cliente;
        t_handshake handshakeCliente;

        int socket_cliente = esperar_cliente(loggerMemory, "Kernel Memory", socketServidorMemoria);

        handshakeCliente = recibir_handshake(socket_cliente, loggerMemory, &opcode_recibido_cliente);

        if(opcode_recibido_cliente == KS_HANDSHAKE && handshakeCliente.modulo == KERNEL_SCHEDULER){
            log_info(loggerMemory, "Handshake válido con %s ",
                    nombre_modulo(handshakeCliente.modulo));

            enviar_handshake(socket_cliente, KM_HANDSHAKE, KERNEL_MEMORY, 1);
            log_info(loggerMemory, "Respuesta de handshake enviada. Modulo: %s - ID: %d ",
                    nombre_modulo(KERNEL_MEMORY), 1);

            log_info(loggerMemory, "Handshake exitoso con %s",
                    nombre_modulo(handshakeCliente.modulo));
        } else {
            log_error(loggerMemory, "Handshake fallido: se esperaba KERNEL SCHEDULER ");
        }
    }


    return 0;
}


