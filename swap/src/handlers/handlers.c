#include "handlers.h"

extern configValor valoresSwap;

void handle_escribir_stick(int socket_cliente, t_buffer* buffer, t_log* logger) {

    uint32_t numeroBloque = buffer_leer_uint32(buffer);

    void* datos = malloc(valoresSwap.blockSize);

    memcpy(datos, buffer->stream + buffer->offset, valoresSwap.blockSize);

    buffer->offset += valoresSwap.blockSize;

    bool ok = escribir_bloque(numeroBloque, datos);

    free(datos);

    t_paquete* respuesta = crear_paquete(ok ? ESCRITURA_STICK_OK : ESCRITURA_ERROR);

    enviar_paquete(respuesta, socket_cliente);

    eliminar_paquete(respuesta);

    log_info(logger, "## Escritura bloque %d", numeroBloque);
}

void handle_leer_stick(int socket_cliente, t_buffer* buffer, t_log* logger)
{

    uint32_t numeroBloque = buffer_leer_uint32(buffer);

    void* datos = malloc(valoresSwap.blockSize);

    bool ok = leer_bloque(numeroBloque, datos);

    if(!ok){
        free(datos);

        t_paquete* respuesta = crear_paquete(LECTURA_ERROR);

        enviar_paquete(respuesta, socket_cliente);
        eliminar_paquete(respuesta);
        
        return;
    }

    t_paquete* respuesta = crear_paquete(LECTURA_STICK_OK);

    adherir_buffer(respuesta, valoresSwap.blockSize);

    memcpy(respuesta->buffer->stream, datos, valoresSwap.blockSize);

    enviar_paquete(respuesta, socket_cliente);

    eliminar_paquete(respuesta);

    free(datos);

    log_info(logger, "## Lectura bloque %d", numeroBloque);
}