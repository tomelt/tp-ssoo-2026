#include "./cargarConfig.h"


t_log_level logLevel(){
    return log_level_from_string(config_get_string_value(schedulerConfig, "LOG_LEVEL"));
}

char* algoritmoPlanificacion(){
    return config_get_string_value(schedulerConfig, "PLANIFICATION_ALGORITHM");
}

char** algoritmosDeColas(){ 
    return config_get_array_value(schedulerConfig, "QUEUES_ALGORITHMS");
}

int rrQuantum(){ 
    return config_get_int_value(schedulerConfig, "RR_QUANTUM");
}

char* queuePreemption(){ 
    return config_get_string_value(schedulerConfig, "QUEUE_PREEMPTION");
}

int suspensionTimeout(){
    return config_get_int_value(schedulerConfig, "SUSPENSION_TIMEOUT");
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
    valoresScheduler.planificationAlgorithm = algoritmoPlanificacion();
    valoresScheduler.queuesAlgorithms = algoritmosDeColas();
    valoresScheduler.rrQuantum = rrQuantum();
    valoresScheduler.queuePreemption = queuePreemption();
    valoresScheduler.suspensionTimeout = suspensionTimeout();
    valoresScheduler.puertoScheduler = puertoScheduler();
    valoresScheduler.ipMemoria = ipMemoria();
    valoresScheduler.puertoMemoria = puertoMemoria();
}