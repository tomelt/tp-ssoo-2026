#include "cargarConfig.h"

t_log_level logLevel(t_config* stick_config){
    return log_level_from_string(config_get_string_value(stick_config, "LOG_LEVEL")); 
}

void copiarConfig(t_config* stick_config, configValor* valores_stick){
    valores_stick->memoryDelay = config_get_int_value(stick_config, "MEMORY_DELAY");
    valores_stick->ipMemoria = config_get_string_value(stick_config, "IP_MEMORIA");
    valores_stick->log_level = logLevel(stick_config);
    valores_stick->puertoMemoria = config_get_string_value(stick_config, "PUERTO_MEMORIA");
    valores_stick->puertoStick = config_get_string_value(stick_config, "PUERTO_STICK");
}