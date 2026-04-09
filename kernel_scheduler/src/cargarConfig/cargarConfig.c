#include "./cargarConfig.h"

t_log_level logLevel(){
    return log_level_from_string(config_get_string_value(schedulerConfig, "LOG_LEVEL"));
}

char* algoritmoPlanificacion(){
    return config_get_string_value(schedulerConfig, "PLANIFICATION_ALGORITHM");
}

char* algoritmosDeColas(){ //este no estoy seguro
    return config_get_string_value(schedulerConfig, "PLANIFICATION_ALGORITHM");
}

char* rrQuantum(){ //este no estoy seguro
    return config_get_string_value(schedulerConfig, "RR_QUANTUM");
}

char* queuePreemption(){ //este no estoy seguro
    return config_get_string_value(schedulerConfig, "QUEUE_PREEMPTION");
}

char* suspensionTimeout(){
    return config_get_string_value(schedulerConfig, "SUSPENSION_TIMEOUT");
}

char* puertoScheduler(){
    return config_get_string_value(schedulerConfig, "PUERTO_SCHEDULER");
}

char* ipMemoria(){
    return config_get_string_value(schedulerConfig, "IP_MEMORIA");
}

char* puertoMemoria(){
    return config_get_string_value(schedulerConfig, "PUERTO_MEMORIA");
}

void copiarConfig(){
    valoresScheduler.log_level = logLevel();
    valoresScheduler.planaficationAlgorithm = algoritmoPlanificacion();
    valoresScheduler.queuesAlgorithms = algoritmosDeColas();
    valoresScheduler.rrQuantum = rrQuantum();
    valoresScheduler.queuePreemption = queuePreemption();
    valoresScheduler.suspensionTimeout = suspensionTimeout();
    valoresScheduler.puertoScheduler = puertoScheduler();
    valoresScheduler.ipMemoria = ipMemoria();
    valoresScheduler.puertoMemoria = puertoMemoria();
}