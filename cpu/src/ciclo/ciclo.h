#ifndef CICLO_H_
#define CICLO_H_
#include "../contexto/contexto.h"
#include <commons/log.h>
#include "../decode/decode.h"
#include "../execute/execute.h"
#include "../syscall/syscall.h"
#include "../memoria/memoria.h"
#include "../interrupciones/interrupciones.h"
#include <stdlib.h>

void ejecutar_proceso(uint32_t pid, t_contexto_cpu* contexto, uint32_t tam_max_segmento,
                       int socket_memoria, int socket_dispatch, int socket_interrupt, t_log* logger);
#endif