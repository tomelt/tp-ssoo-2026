#include <cargarConfig/cargarConfig.h>

t_log_level logLevel(){
    return log_level_from_string(config_get_string_value(ioConfig, "LOG_LEVEL")); 
}

char* ipScheduler(){
    return config_get_string_value(ioConfig, "IP_SCHEDULER");
}

char* puertoScheduler(){
    return config_get_string_value(ioConfig, "PUERTO_SCHEDULER");
}

void cargarConfig(){
    valoresIo.log_level = logLevel();
    valoresIo.ipScheduler = ipScheduler();
    valoresIo.puertoScheduler = puertoScheduler();
}