#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>

t_config* cpuConfig = NULL;
configValor valoresCpu;

int main(int argc, char* argv[]) {
    size_t aux_bytes;

    int32_t handshake = 1;
    int32_t handshake_result = 0;

    saludar("cpu");

    cpuConfig = iniciarConfig("cpu.config");
    copiarConfig();

    t_log * loggerCpu = iniciarLog("cpu.log", "LogCpu", valoresCpu.log_level);
    log_info(loggerCpu, "## CPU iniciado correctamente");


    int socket_scheduler = iniciar_cliente(valoresCpu.ipScheduler, valoresCpu.puertoScheduler);

    aux_bytes = send(socket_scheduler, &handshake, sizeof(int32_t), 0);
    aux_bytes = recv(socket_scheduler, &handshake_result, sizeof(int32_t), MSG_WAITALL);

    if (handshake_result) {
        log_info(loggerCpu, "Conexion correcta");
    } else {
        log_error(loggerCpu, "Conexion fallida");
    }

    int socket_memoria = iniciar_cliente(valoresCpu.ipMemoria, valoresCpu.puertoMemoria);

    aux_bytes = send(socket_memoria, &handshake, sizeof(int32_t), 0);
    aux_bytes = recv(socket_memoria, &handshake_result, sizeof(int32_t), MSG_WAITALL);

    if (handshake_result) {
        log_info(loggerCpu, "Conexion correcta");
    } else {
        log_error(loggerCpu, "Conexion fallida");
    }

    int socket_kernel_memory = iniciar_cliente(valoresCpu.ip_kernel_memory, valoresCpu.puerto_kernel_memory);

    aux_bytes = send(socket_kernel_memory, &handshake, sizeof(int32_t), 0);
    aux_bytes = recv(socket_kernel_memory, &handshake_result, sizeof(int32_t), MSG_WAITALL);

    if (handshake_result) {
        log_info(loggerCpu, "Conexion correcta");
    } else {
        log_error(loggerCpu, "Conexion fallida");
    }


    return 0;
}
