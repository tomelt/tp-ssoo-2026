#include <cargarConfig/cargarConfig.h>

t_log_level logLevel(){
    return log_level_from_string(config_get_string_value(cpuConfig, "LOG_LEVEL")); 
}

int32_t idCpu(){
    return config_get_int_value(cpuConfig, "ID_CPU");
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

char* ip_kernel_memory() {
    return config_get_string_value(cpuConfig, "IP_KERNEL_MEMORY");
}

char* puerto_kernel_memory() {
    return config_get_string_value(cpuConfig, "PUERTO_KERNEL_MEMORY");
}

int32_t segmentMaxSize(){   // NUEVO
    return config_get_int_value(cpuConfig, "SEGMENT_MAX_SIZE");
}

void copiarConfig(){
    valoresCpu.log_level = logLevel();
    valoresCpu.idCpu = idCpu();
    valoresCpu.ipMemoria = ipMemoria();
    valoresCpu.puertoMemoria = puertoMemoria();
    valoresCpu.ipScheduler = ipScheduler();
    valoresCpu.puertoScheduler = puertoScheduler();
    valoresCpu.ip_kernel_memory = ip_kernel_memory();
    valoresCpu.puerto_kernel_memory = puerto_kernel_memory();
    valoresCpu.segmentMaxSize = segmentMaxSize();   // NUEVO
}