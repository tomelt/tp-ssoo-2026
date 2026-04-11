#include "paquetes.h" 



    t_handshake recibir_handshake(int socket, t_log* logger, t_opcode* opcode_recibido){
        t_handshake handshake;
        handshake.modulo = DESCONOCIDO;
        handshake.id = -1;

        int32_t resultado = deserializar_paquete(socket, logger, opcode_recibido, &handshake);

        if(resultado == 1){
            log_info(logger, "Handshake recibido  Modulo: %s - ID: %d \n",
                    nombre_modulo(handshake.modulo), handshake.id);
        } else {
            log_error(logger, "Error al deserializar handshake \n");
        }

        return handshake;
    }
   





void enviar_handshake(int socket, t_opcode opcode, t_modulos modulo, int32_t id){
    t_handshake handshake;
    handshake.modulo = modulo;
    handshake.id = id;

    t_paquete* paquete = crear_paquete(opcode);
    adherir_buffer(paquete, sizeof(t_handshake));
    agregar_a_buffer(paquete->buffer, &handshake, sizeof(t_handshake));

    enviar_paquete(paquete, socket);
}




//
char* nombre_modulo(t_modulos modulo){
    switch(modulo){
        case KERNEL_SCHEDULER: return "KERNEL_SCHEDULER";
        case KERNEL_MEMORY: return "KERNEL_MEMORY";
        case CPU: return "CPU";
        case MEMORY_STICK: return "MEMORY_STICK";
        case SWAP: return "SWAP";
        case IO: return "IO";
        default: return "DESCONOCIDO";
    }
}
////////
//

t_paquete* crear_paquete(t_opcode codigo_operacion) {
    t_paquete* paquete = malloc(sizeof(t_paquete));
    paquete->opcode = codigo_operacion;

    return paquete;
}

void adherir_buffer(t_paquete* paquete, unsigned int size) {
    paquete->buffer = malloc(sizeof(t_buffer));
    paquete->buffer->size = size;
    paquete->buffer->offset = 0;
    paquete->buffer->stream = malloc(paquete->buffer->size);
}

void agregar_a_buffer(t_buffer* buffer, void* data, unsigned int size) {
    memcpy(buffer->stream + buffer->offset, data, size);
    buffer->offset += size;
}

void leer_de_buffer(t_buffer* buffer, void* data, unsigned int size) {
    memcpy(data, buffer->stream + buffer->offset, size);
    buffer->offset += size;
}

void buffer_agregar_uint32(t_buffer* buffer, uint32_t data) {
    agregar_a_buffer(buffer, &data, sizeof(uint32_t));
}

void buffer_agregar_uint8(t_buffer* buffer, uint8_t data) {
    agregar_a_buffer(buffer, &data, sizeof(uint8_t));
}

void buffer_agregar_string(t_buffer* buffer, uint32_t longitud, char* string) {
    agregar_a_buffer(buffer, &longitud, sizeof(uint32_t));
    agregar_a_buffer(buffer, string, longitud);
}

uint32_t buffer_leer_uint32(t_buffer* buffer) {
    uint32_t data;

    leer_de_buffer(buffer, &data, sizeof(uint32_t));

    return data;
}


uint8_t buffer_leer_uint8(t_buffer* buffer) {
    uint8_t data;

    leer_de_buffer(buffer, &data, sizeof(uint8_t));

    return data;
}


char* buffer_leer_string(t_buffer* buffer, uint32_t longitud) {
    char* data = malloc(longitud);
    leer_de_buffer(buffer, data, longitud);

    return data;
}

void* serializar_paquete(t_paquete* paquete, uint32_t bytes)
{
    void * magic = malloc(bytes);
    int desplazamiento = 0;

    memcpy(magic + desplazamiento, &(paquete->opcode), sizeof(uint32_t));
    desplazamiento+= sizeof(uint32_t);
    memcpy(magic + desplazamiento, &(paquete->buffer->size), sizeof(uint32_t));
    desplazamiento+= sizeof(uint32_t);
    memcpy(magic + desplazamiento, paquete->buffer->stream, paquete->buffer->size);
    desplazamiento+= paquete->buffer->size;

    return magic;
}

void enviar_paquete(t_paquete* paquete, int socket_cliente)
{
    int bytes = paquete->buffer->size + sizeof(int) + sizeof(unsigned int);
    void* a_enviar = serializar_paquete(paquete, bytes);

    send(socket_cliente, a_enviar, bytes, 0);

    free(a_enviar);
    eliminar_paquete(paquete);
}



int32_t deserializar_paquete(int socket, t_log* logger, t_opcode* opcode_out, t_handshake* handshake_out){
    t_paquete* paquete = malloc(sizeof(t_paquete));
    paquete->buffer = malloc(sizeof(t_buffer));
    paquete->buffer->offset = 0;

    recv(socket, &(paquete->opcode), sizeof(t_opcode), MSG_WAITALL);
    recv(socket, &(paquete->buffer->size), sizeof(unsigned int), MSG_WAITALL);

    paquete->buffer->stream = malloc(paquete->buffer->size);
    recv(socket, paquete->buffer->stream, paquete->buffer->size, MSG_WAITALL);

    int32_t resultado = 0;

    *opcode_out = paquete->opcode;
    handshake_out->modulo = DESCONOCIDO;
    handshake_out->id = -1;

    switch(paquete->opcode) {
        case IO_HANDSHAKE:
        case KS_HANDSHAKE:
        case KM_HANDSHAKE: {
            leer_de_buffer(paquete->buffer, &(handshake_out->modulo), sizeof(t_modulos));
            leer_de_buffer(paquete->buffer, &(handshake_out->id), sizeof(int32_t));
            resultado = 1;
            //log_info(logger, "##IO con PID <%d> se ha conectado", handshake_out->id);  //
            break;
        }

        default:
            log_error(logger, "opcode desconocido en el handshake");
            resultado = 0;
            break;
    }

    eliminar_paquete(paquete);
    return resultado;
}



void eliminar_buffer(t_buffer* un_buffer)
{
    if (un_buffer != NULL)
    {
        free(un_buffer->stream);
    }
    free(un_buffer);
}

void eliminar_paquete(t_paquete* paquete)
{
    free(paquete->buffer->stream);
    free(paquete->buffer);
    free(paquete);
}