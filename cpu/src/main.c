#include <errno.h>
#include <commons/error.h>
#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>
#include <utils/handshake/handshake.h>
#include <handshake/handshake.h>

// Uso: ./cpu [Config] [ID]
int main(int argc, char *argv[]) {
  if (argc < 3) {
    errno = 22;
    error_show("Faltan parametros");
    abort();
  }

  t_config *cpuConfig = iniciarConfig(argv[1]);
  configValor *valoresCpu = copiarConfig(cpuConfig, argv[2]);
  t_log *loggerCpu = iniciarLog("cpu.log", "LogCpu", valoresCpu->log_level);
  
  log_info(loggerCpu, "## CPU iniciado correctamente");

  int socket_scheduler = iniciar_cliente(valoresCpu->ipScheduler, valoresCpu->puertoScheduler);

  mandarHandshakeCPU(socket_scheduler, valoresCpu->idCpu);
  resultadoHandshake(socket_scheduler, "Kernel Scheduler", loggerCpu);
  log_info(loggerCpu, "## CPU %u Conectada", valoresCpu->idCpu);

  int socket_kernel_memory = iniciar_cliente(valoresCpu->ip_kernel_memory, valoresCpu->puerto_kernel_memory);
  mandarHandshakeCPU(socket_kernel_memory, valoresCpu->idCpu);
  resultadoHandshake(socket_kernel_memory, "Kernel Memory", loggerCpu);

  return 0;
}
