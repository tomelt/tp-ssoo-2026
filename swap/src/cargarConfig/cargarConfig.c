#include <cargarConfig/cargarConfig.h>

t_log_level logLevel(){
    return log_level_from_string(config_get_string_value(swapConfig, "LOG_LEVEL")); 
}

char* swapFilePath(){
    return config_get_string_value(swapConfig, "SWAP_FILE_PATH");
}

int32_t swapFileSize(){
    return config_get_int_value(swapConfig, "SWAP_FILE_SIZE");
}

int32_t blockSize(){
    return config_get_int_value(swapConfig, "BLOCK_SIZE");
}

char* ipMemoria(){
    return config_get_string_value(swapConfig, "IP_MEMORIA");
}

char* puertoMemoria(){
    return config_get_string_value(swapConfig, "PUERTO_MEMORIA");
}

int memoryDelay(){
    return config_get_int_value(swapConfig, "MEMORY_DELAY");
}

void copiarConfig(){
    valoresSwap.log_level = logLevel();
    valoresSwap.swapFilePath = swapFilePath();
    valoresSwap.swapFileSize = swapFileSize();
    valoresSwap.blockSize = blockSize();
    valoresSwap.ipMemoria = ipMemoria();
    valoresSwap.puertoMemoria = puertoMemoria();
    valoresSwap.memoryDelay = memoryDelay();
}
