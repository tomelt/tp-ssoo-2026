#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <cargarConfig/cargarConfig.h>
#include <utils/sockets/sockets.h>
#include <utils/handshake/handshake.h>

t_config* cpuConfig = NULL;
configValor valoresCpu;

//Uso: ./cpu [Config] [ID]
int main(int argc, char* argv[]) {
    if (argc < 3)
    {
      printf ("Faltan parametros\n");
      return EXIT_FAILURE;
    }

    cpuConfig = iniciarConfig(argv[1]);
    copiarConfig();

    uint32_t idCpu = atoi(argv[2]);

    t_log * loggerCpu = iniciarLog("cpu.log", "LogCpu", valoresCpu.log_level);
    log_info(loggerCpu, "## CPU iniciado correctamente");


    int socket_scheduler = iniciar_cliente(valoresCpu.ipScheduler, valoresCpu.puertoScheduler);

    //La CPU se conecta a los Memory Sticks cuando el Scheduler o la Memoria le avisan,
    /*
    int socket_memoria = iniciar_cliente(valoresCpu.ipMemoria, valoresCpu.puertoMemoria);
    mandarHandshake(socket_memoria, idCpu, CPU_HANDSHAKE);
    resultadoHandshake(socket_memoria, "MEMORY STICK", loggerCpu);
    */
    

    int socket_kernel_memory = iniciar_cliente(valoresCpu.ip_kernel_memory, valoresCpu.puerto_kernel_memory);
    mandarHandshake(socket_kernel_memory, idCpu, CPU_HANDSHAKE);
    resultadoHandshake(socket_kernel_memory, "Kernel Memory", loggerCpu);
    
    //LUEGO TENGO QUE HACER UN SOCKET DISPATCH E INTERRUPT PARA SHCEDULER??s


    return 0;
}
