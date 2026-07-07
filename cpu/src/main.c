#include <errno.h>
#include <commons/error.h>
#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <utils/sockets/sockets.h>
#include <utils/paquetes/paquetes.h>
#include <utils/handshake/handshake.h>
#include <cargarConfig/cargarConfig.h>
#include <contexto/contexto.h>
#include <ciclo/ciclo.h>
#include <fcntl.h>
#include <string.h>
#include <handshake/handshake.h>
#include <registros/registros.h>
#include <ciclos/ciclo/ciclo.h>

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

  // dispatch
  int socket_dispatch = iniciar_cliente(valoresCpu->ipScheduler, valoresCpu->puertoScheduler);
  mandarHandshakeDispatch(socket_dispatch, valoresCpu->idCpu);
  resultadoHandshake(socket_dispatch, "Scheduler Dispatch", loggerCpu);

  // interrupt
  int socket_interrupt = iniciar_cliente(valoresCpu->ipScheduler, valoresCpu->puertoScheduler);
  mandarHandshakeInterrupt(socket_interrupt, valoresCpu->idCpu);
  resultadoHandshake(socket_interrupt, "Scheduler Interrupt", loggerCpu);
  
  
  log_info(loggerCpu, "## CPU %u Conectada", valoresCpu->idCpu);
 
  int socket_kernel_memory = iniciar_cliente(valoresCpu->ip_kernel_memory, valoresCpu->puerto_kernel_memory);
  mandarHandshakeCPU(socket_kernel_memory, valoresCpu->idCpu);
  resultadoHandshake(socket_kernel_memory, "Kernel Memory", loggerCpu);

  while(1) {
    t_paquete* paquete = recibir_paquete(socket_dispatch);
    if (paquete == NULL) {
      log_error(loggerCpu, "Se desconecto Kernel Scheduler");
      break;
    }
 
    if (paquete->opcode == DISPATCH_PROCESO) {
      uint32_t pid = buffer_leer_uint32(paquete->buffer);
      uint32_t pc = buffer_leer_uint32(paquete->buffer);
      eliminar_paquete(paquete);

    // 1. Pedir contexto al Kernel Memory
      t_registros registros;
      inicializar_registros(&registros);
      pedir_contexto(pid, &registros, socket_kernel_memory, loggerCpu);

    // 2. Ejecutar ciclo de instrucción
      ejecutar_ciclo(pid, &registros, socket_kernel_memory, socket_dispatch, socket_interrupt, loggerCpu);

    // 3. Devolver contexto actualizado al Kernel Memory
      devolver_contexto(pid, &registros, socket_kernel_memory, loggerCpu);
    }

    
  }


  return 0;
}
