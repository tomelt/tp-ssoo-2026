#include <cargarConfig/cargarConfig.h>

void copiarConfig(t_config* swap_config, configValor* valores_swap){
    valores_swap->log_level = log_level_de_config(swap_config);
    valores_swap->swapFilePath = config_get_string_value(swap_config, "SWAP_FILE_PATH");
    valores_swap->swapFileSize = config_get_string_value(swap_config, "SWAP_FILE_SIZE");
    valores_swap->blockSize = config_get_string_value(swap_config, "BLOCK_SIZE");
    valores_swap->ipMemoria = config_get_string_value(swap_config, "IP_MEMORIA");
    valores_swap->puertoMemoria = config_get_string_value(swap_config, "PUERTO_MEMORIA");
}
