#include <cargarConfig/cargarConfig.h>

t_log_level logLevel(){
    return log_level_from_string(config_get_string_value(swapConfig, "LOG_LEVEL")); 
}

char* swapFilePath(){
    return config_get_string_value(swapConfig, "SWAP_FILE_PATH");
}

char* swapFileSize(){
    return config_get_string_value(swapConfig, "SWAP_FILE_SIZE");
}

char* blockSize(){
    return config_get_string_value(swapConfig, "BLOCK_SIZE");
}

char* ipMemoria(){
    return config_get_string_value(swapConfig, "IP_MEMORIA");
}

char* puertoMemoria(){
    return config_get_string_value(swapConfig, "PUERTO_MEMORIA");
}

void copiarConfig(){
    valoresSwap.log_level = logLevel();
    valoresSwap.swapFilePath = swapFilePath();
    valoresSwap.swapFileSize = swapFileSize();
    valoresSwap.blockSize = blockSize();
    valoresSwap.ipMemoria = ipMemoria();
    valoresSwap.puertoMemoria = puertoMemoria();
}
