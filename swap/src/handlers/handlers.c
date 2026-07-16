#include "handlers.h"

extern configValor valoresSwap;

void handle_escribir_stick(int socket_cliente, t_buffer* buffer, t_log* logger) {
    uint32_t numeroBloque = buffer_leer_uint32(buffer);

    void* datos = malloc(valoresSwap.blockSize);
    memset(datos, 0, valoresSwap.blockSize); 

    uint32_t bytes_utiles = buffer->size - sizeof(uint32_t);

    // Seguridad: Si por algún motivo nos mandan de más, cortamos en blockSize
    if (bytes_utiles > valoresSwap.blockSize) {
        bytes_utiles = valoresSwap.blockSize;
    }

    // 4. Copiamos de forma segura SOLO lo que vino
    memcpy(datos, buffer->stream + buffer->offset, bytes_utiles);
    buffer->offset += bytes_utiles; // Avanzamos el offset (opcional, pero buena práctica)

    // 5. Escribimos en el archivo físico
    bool ok = escribir_bloque(numeroBloque, datos);
    free(datos);

    // 6. Respondemos a Kernel Memory
    t_paquete* respuesta = crear_paquete(ok ? ESCRITURA_STICK_OK : ESCRITURA_ERROR);
    adherir_buffer(respuesta, 0);
    enviar_paquete(respuesta, socket_cliente);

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

        adherir_buffer(respuesta, 0); 

        enviar_paquete(respuesta, socket_cliente);
        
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