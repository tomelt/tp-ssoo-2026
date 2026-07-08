#include <cargarConfig/cargarConfig.h>

t_log_level logLevel(){
    return log_level_from_string(config_get_string_value(stickConfig, "LOG_LEVEL")); 
}

int memoryDelay(){
    return config_get_int_value(stickConfig, "MEMORY_DELAY");
}

char* ipMemoria(){
    return config_get_string_value(stickConfig, "IP_MEMORIA");
}

char* puertoMemoria(){
    return config_get_string_value(stickConfig, "PUERTO_MEMORIA");
}

char* puertoStick(){
    return config_get_string_value(stickConfig, "PUERTO_STICK");
}

char* ipPropia(){
    return config_get_string_value(stickConfig, "IP_PROPIA");
}

void copiarConfig(){
    valoresStick.log_level = logLevel();
    valoresStick.memoryDelay = memoryDelay();
    valoresStick.ipMemoria = ipMemoria();
    valoresStick.puertoMemoria = puertoMemoria();
    valoresStick.puertoStick = puertoStick();
    valoresStick.ipPropia = ipPropia();
}