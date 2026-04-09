#include <cargarConfig/cargarConfig.h>

t_log_level logLevel(){
    return log_level_from_string(config_get_string_value(cpuConfig, "LOG_LEVEL")); 
}

char* ipMemoria(){
    return config_get_string_value(cpuConfig, "IP_MEMORIA");
}

char* puertoMemoria(){
    return config_get_string_value(cpuConfig, "PUERTO_MEMORIA");
}

char* ipScheduler(){
    return config_get_string_value(cpuConfig, "IP_SCHEDULER");
}

char* puertoScheduler(){
    return config_get_string_value(cpuConfig, "PUERTO_SCHEDULER");
}

void copiarConfig(){
    valoresCpu.log_level = logLevel();
    valoresCpu.ipMemoria = ipMemoria();
    valoresCpu.puertoMemoria = puertoMemoria();
    valoresCpu.ipScheduler = ipScheduler();
    valoresCpu.puertoScheduler = puertoScheduler();    
}