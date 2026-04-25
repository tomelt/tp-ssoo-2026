#include <cargarConfig/cargarConfig.h>

configValor *copiarConfig(t_config* config_kmemory) {
    configValor *valores_kmemory = malloc(sizeof(configValor));

    valores_kmemory->log_level = log_level_de_config(config_kmemory);
    valores_kmemory->segmentMaxSize = config_get_int_value(config_kmemory, "SEGMENT_MAX_SIZE");
    valores_kmemory->allocationStrategy = config_get_string_value(config_kmemory, "ALLOCATION_STRATEGY");
    valores_kmemory->instructionDelay = config_get_int_value(config_kmemory, "INSTRUCTION_DELAY");
    valores_kmemory->compactionDelay = config_get_int_value(config_kmemory, "COMPACTION_DELAY");
    valores_kmemory->scriptsBasePath = config_get_string_value(config_kmemory, "SCRIPTS_BASEPATH");
    valores_kmemory->puertoMemoria = config_get_string_value(config_kmemory, "PUERTO_MEMORY");

    return valores_kmemory;
}