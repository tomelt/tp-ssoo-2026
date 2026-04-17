#include "cargarConfig.h"

void copiarConfig(t_config* memoria_config, configValor* valores_memory) {
    valores_memory->log_level = log_level_de_config(memoria_config);
    valores_memory->segmentMaxSize = config_get_string_value(memoria_config, "SEGMENT_MAX_SIZE");
    valores_memory->allocationStrategy = config_get_string_value(memoria_config, "ALLOCATION_STRATEGY");
    valores_memory->instructionDelay = config_get_string_value(memoria_config, "INSTRUCTION_DELAY");
    valores_memory->compactionDelay = config_get_string_value(memoria_config, "COMPACTION_DELAY");
    valores_memory->scriptsBasePath = config_get_string_value(memoria_config, "SCRIPTS_BASEPATH");
    valores_memory->puertoMemoria = config_get_string_value(memoria_config, "PUERTO_MEMORY");
    
}