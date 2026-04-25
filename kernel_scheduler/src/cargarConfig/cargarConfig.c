#include "./cargarConfig.h"

configValor *copiarConfig(t_config* scheduler_config){
    configValor *valores_scheduler = malloc(sizeof(configValor));

    valores_scheduler->log_level = log_level_de_config(scheduler_config);
    valores_scheduler->planificationAlgorithm = config_get_string_value(scheduler_config, "PLANIFICATION_ALGORITHM");
    valores_scheduler->queuesAlgorithms = config_get_array_value(scheduler_config, "QUEUES_ALGORITHMS");
    valores_scheduler->rrQuantum = config_get_int_value(scheduler_config, "RR_QUANTUM");
    valores_scheduler->queuePreemption = config_get_string_value(scheduler_config, "QUEUE_PREEMPTION");
    valores_scheduler->suspensionTimeout = config_get_int_value(scheduler_config, "SUSPENSION_TIMEOUT");
    valores_scheduler->puertoScheduler = config_get_string_value(scheduler_config, "PUERTO_SCHEDULER");
    valores_scheduler->ipMemoria = config_get_string_value(scheduler_config, "IP_MEMORIA");
    valores_scheduler->puertoMemoria = config_get_string_value(scheduler_config, "PUERTO_MEMORIA");

    return valores_scheduler;
}