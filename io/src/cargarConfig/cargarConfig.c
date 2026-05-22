#include <cargarConfig/cargarConfig.h>

configValor *cargarConfig(t_config *io_config, char *identificador) {
    configValor *valores_io = malloc(sizeof(configValor));

    valores_io->log_level = log_level_de_config(io_config);
    valores_io->ipScheduler = config_get_string_value(io_config, "IP_SCHEDULER");
    valores_io->puertoScheduler = config_get_string_value(io_config, "PUERTO_SCHEDULER");
    valores_io->identificador = string_duplicate(identificador);
    valores_io->longitud_ident = string_length(identificador) + 1;

    return valores_io;
}