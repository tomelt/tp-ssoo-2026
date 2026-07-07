#include <errno.h>
#include <commons/error.h>
#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <utils/sockets/sockets.h>
#include <utils/paquetes/paquetes.h>
#include <utils/handshake/handshake.h>
#include <cargarConfig/cargarConfig.h>
#include <handshake/handshake.h>
#include <operaciones/operaciones.h>

//Uso: ./io [Archivo Config] [Tipo]
int main(int argc, char* argv[]) {
    if (argc < 3) {
        errno = 22;
        error_show("Faltan parametros");
        abort();
    }

    t_config* ioConfig = iniciarConfig(argv[1]);
    configValor *valoresIo = cargarConfig(ioConfig, argv[2]);
    t_log* loggerIo = iniciarLog("io.log", "LogIO", valoresIo->log_level);
    
    log_info(loggerIo, "## IO iniciado correctamente");

    int socket_scheduler = iniciar_cliente(valoresIo->ipScheduler, valoresIo->puertoScheduler);
    mandarHandshakeIO(socket_scheduler, loggerIo, valoresIo->identificador, valoresIo->longitud_ident);
    
    log_info(loggerIo, "## Conectado a Kernel Scheduler");

    while(1){
        t_paquete* paquete = recibir_paquete(socket_scheduler);
        if(paquete == NULL){
            log_error(loggerIo, "Se desconecto Kernel Scheduler");
            break;
        }

        switch (paquete->opcode)
        {
        case IO_SLEEP:
            ejecutarSleep(paquete, socket_scheduler, loggerIo);
            break;
        case IO_STDIN:
            ejecutarStdin(paquete, socket_scheduler, loggerIo);
            break;
        case IO_STDOUT:
            ejecutarStdout(paquete, socket_scheduler, loggerIo);
            break;
        default:
            log_warning(loggerIo, "Opcode desconocido %d", paquete->opcode);
            break;
        }
        eliminar_paquete(paquete);
    }

    return 0;
}
