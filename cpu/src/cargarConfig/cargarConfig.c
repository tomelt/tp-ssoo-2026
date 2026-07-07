#include <cargarConfig/cargarConfig.h>

configValor *copiarConfig(t_config *config_cpu, char *id) {
    configValor *valores_cpu = malloc(sizeof(configValor));

    valores_cpu->log_level = log_level_de_config(config_cpu);
    valores_cpu->ipMemoria = config_get_string_value(config_cpu, "IP_MEMORIA");
    valores_cpu->puertoMemoria = config_get_string_value(config_cpu, "PUERTO_MEMORIA");
    valores_cpu->ipScheduler = config_get_string_value(config_cpu, "IP_SCHEDULER");
    valores_cpu->puertoScheduler = config_get_string_value(config_cpu, "PUERTO_SCHEDULER");
    valores_cpu->ip_kernel_memory = config_get_string_value(config_cpu, "IP_KERNEL_MEMORY");
    valores_cpu->puerto_kernel_memory = config_get_string_value(config_cpu, "PUERTO_KERNEL_MEMORY");
    valores_cpu->idCpu = atoi(id);

    return valores_cpu;
}