#include <cargarConfig/cargarConfig.h>

void copiarConfig(t_config* cpu_config, configValor* valores_cpu){
    valores_cpu->log_level = log_level_de_config(cpu_config);
    valores_cpu->ipMemoria = config_get_string_value(cpu_config, "IP_MEMORIA");
    valores_cpu->puertoMemoria = config_get_string_value(cpu_config, "PUERTO_MEMORIA");
    valores_cpu->ipScheduler = config_get_string_value(cpu_config, "IP_SCHEDULER");
    valores_cpu->puertoScheduler = config_get_string_value(cpu_config, "PUERTO_SCHEDULER");
    valores_cpu->ip_kernel_memory = config_get_string_value(cpu_config, "IP_KERNEL_MEMORY");
    valores_cpu->puerto_kernel_memory = config_get_string_value(cpu_config, "PUERTO_KERNEL_MEMORY");
}