#include "cargarConfig.h"

void cargarConfig(t_config* io_config, configValor* valores_io){
    valores_io->log_level = log_level_de_config(io_config);
    valores_io->ipScheduler = config_get_string_value(io_config, "IP_SCHEDULER");
    valores_io->puertoScheduler = config_get_string_value(io_config, "PUERTO_SCHEDULER");
}