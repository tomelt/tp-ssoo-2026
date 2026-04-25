#include <cargarConfig/cargarConfig.h>

configValor *copiarConfig(t_config *config_swap) {
    configValor *valores_swap = malloc(sizeof(configValor));

    valores_swap->log_level = log_level_de_config(config_swap);
    valores_swap->swapFilePath = config_get_string_value(config_swap, "SWAP_FILE_PATH");
    valores_swap->swapFileSize = config_get_int_value(config_swap, "SWAP_FILE_SIZE");
    valores_swap->blockSize = config_get_int_value(config_swap, "BLOCK_SIZE");
    valores_swap->ipMemoria = config_get_string_value(config_swap, "IP_MEMORIA");
    valores_swap->puertoMemoria = config_get_string_value(config_swap, "PUERTO_MEMORIA");

    return valores_swap;
}
