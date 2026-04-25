#include <cargarConfig/cargarConfig.h>

configValor *copiarConfig(t_config *config_memory, char *tam_memory) {
    configValor *valores_stick = malloc(sizeof(configValor));

    valores_stick->log_level = log_level_de_config(config_memory);
    valores_stick->memoryDelay = config_get_int_value(config_memory, "MEMORY_DELAY");
    valores_stick->ipMemoria = config_get_string_value(config_memory, "IP_MEMORIA");
    valores_stick->puertoMemoria = config_get_string_value(config_memory, "PUERTO_MEMORIA");
    valores_stick->puertoStick = config_get_string_value(config_memory, "PUERTO_STICK");
    valores_stick->tamMemory = atoi(tam_memory);

    return valores_stick;
}