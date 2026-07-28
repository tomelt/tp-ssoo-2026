#include <utils/hello.h>
#include <utils/iniciar/iniciar.h>
#include <utils/sockets/sockets.h>
#include <utils/paquetes/paquetes.h>
#include <utils/handshake/handshake.h>
#include <cargarConfig/cargarConfig.h>
#include <contexto/contexto.h>
#include <ciclo/ciclo.h>
#include <string.h>
#include <handshake/handshake.h>
#include <sticks/sticks.h>
#include <interrupciones/interrupciones.h>


t_config* cpuConfig = NULL;
configValor valoresCpu;

//Uso: ./cpu [Archivo Config] [Identificador]
int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Uso: ./cpu [Archivo Config] [Identificador]\n");
        return EXIT_FAILURE;
    }
    
    cpuConfig = iniciarConfig(argv[1]);
    
    copiarConfig();
    
    uint32_t id_cpu = (uint32_t) valoresCpu.idCpu;
    
    char nombre_log[32];
    
    snprintf(nombre_log, sizeof(nombre_log), "cpu_%s.log", argv[2]);
    
    t_log* loggerCpu = iniciarLog(nombre_log, "LogCPU", valoresCpu.log_level);
   
    log_info(loggerCpu, "## CPU %u iniciada correctamente", id_cpu);
    
    
    // === Kernel Memory ===
    int socket_memoria = iniciar_cliente(valoresCpu.ip_kernel_memory, valoresCpu.puerto_kernel_memory);
    mandarHandshakeCPU(socket_memoria, CPU_HANDSHAKE, id_cpu);
    resultadoHandshake(socket_memoria, "KERNEL MEMORY", loggerCpu);
    log_info(loggerCpu, "## Conectado a Kernel Memory");
    iniciar_sticks_locales();
    recibir_lista_sticks(socket_memoria, id_cpu, loggerCpu);
    
    
    // === Kernel Scheduler - dispatch ===
    int socket_dispatch = iniciar_cliente(valoresCpu.ipScheduler, valoresCpu.puertoScheduler);
    mandarHandshakeCPU(socket_dispatch, CPU_DISPATCH_HANDSHAKE, id_cpu);
    resultadoHandshake(socket_dispatch, "KERNEL SCHEDULER (dispatch)", loggerCpu);
    
    
    // === Kernel Scheduler - interrupt ===
    int socket_interrupt = iniciar_cliente(valoresCpu.ipScheduler, valoresCpu.puertoScheduler);
    mandarHandshakeCPU(socket_interrupt, CPU_INTERRUPT_HANDSHAKE, id_cpu);
    resultadoHandshake(socket_interrupt, "KERNEL SCHEDULER (interrupt)", loggerCpu);
    log_info(loggerCpu, "## Conectado a Kernel Scheduler");
    
    
    // Hilo dedicado a interrupciones: recv bloqueante + flag protegido por mutex.
    // (Reemplaza al viejo fcntl O_NONBLOCK, que rompía recibir_paquete)
    
    iniciar_interrupciones(socket_interrupt, loggerCpu);
    
    
    while (1) {
        t_paquete* dispatch = recibir_paquete(socket_dispatch);
        if (dispatch == NULL) {
            log_error(loggerCpu, "Se desconectó Kernel Scheduler");
            break;
        }
        if (dispatch->opcode != DISPATCH_PROCESO) {
            log_error(loggerCpu,
                      "Se esperaba DISPATCH_PROCESO y llegó opcode %d - paquete descartado",
                      dispatch->opcode);
            eliminar_paquete(dispatch);
            continue;
        }
        uint32_t pid = buffer_leer_uint32(dispatch->buffer);
        buffer_leer_uint32(dispatch->buffer); // PC del dispatch: no se usa, el contexto manda
        eliminar_paquete(dispatch);
        // Descarta interrupciones tardías del proceso anterior:
        // el timer de quantum de ESTE proceso arranca recién con este dispatch.
        limpiar_interrupcion();
        t_contexto_cpu contexto;
        pedir_contexto(socket_memoria, pid, &contexto, loggerCpu);
        ejecutar_proceso(pid, &contexto, (uint32_t) valoresCpu.segmentMaxSize,
                          socket_memoria, socket_dispatch, socket_interrupt, loggerCpu);
        destruir_contexto_parcial(&contexto, loggerCpu);
    }
    return 0;
}