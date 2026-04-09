#include <cargarConfig/cargarConfig.h>

t_log_level logLevel(){
    return log_level_from_string(config_get_string_value(memoriaConfig, "LOG_LEVEL")); 
}

char* segmentMaxSize(){
    return config_get_string_value(memoriaConfig, "SEGMENT_MAX_SIZE");
}

char* allocationStrategy(){
    return config_get_string_value(memoriaConfig, "ALLOCATION_STATEGY");
}

char* instructionDelay(){
    return config_get_string_value(memoriaConfig, "INSTRUCION_DELAY");
}

char* compactionDelay(){
    return config_get_string_value(memoriaConfig, "COMPACTION_DELAY");
}

char* sctriptsBasePath(){
    return config_get_string_value(memoriaConfig, "SCRIPTS_BASEPATH");
}

char* puertoMemoria(){
    return config_get_string_value(memoriaConfig, "PUERTO_MEMORY");
}

void copiarConfig(){
    valoresMemory.log_level = logLevel();
    valoresMemory.segmentMaxSize = segmentMaxSize();
    valoresMemory.allocationStrategy = allocationStrategy();
    valoresMemory.instructionDelay = instructionDelay();
    valoresMemory.compactionDelay = compactionDelay();
    valoresMemory.sctriptsBasePath = sctriptsBasePath();
    valoresMemory.puertoMemoria = puertoMemoria();
    
}