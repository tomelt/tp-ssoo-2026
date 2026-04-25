#include "config_utils.h"

t_log_level log_level_de_config(t_config *config) {
    return log_level_from_string(config_get_string_value(config, "LOG_LEVEL"));
}