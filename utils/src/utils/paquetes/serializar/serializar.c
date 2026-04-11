#include "serializar.h" 

void* serializar_paquete(t_paquete* paquete, int bytes) {
    void * magic = malloc(bytes);
    int desplazamiento = 0;

    memcpy(magic + desplazamiento, &(paquete->opcode), sizeof(t_opcode));
    desplazamiento += sizeof(t_opcode);
    
    memcpy(magic + desplazamiento, &(paquete->buffer->size), sizeof(unsigned int));
    desplazamiento += sizeof(unsigned int);
    
    memcpy(magic + desplazamiento, paquete->buffer->stream, paquete->buffer->size);
    desplazamiento += paquete->buffer->size;

    return magic;
}

//Recibo el paquete o desearializar paquete
t_paquete* recibir_paquete(int socket) {
    t_paquete* paquete = malloc(sizeof(t_paquete));
    
    if (recv(socket, &(paquete->opcode), sizeof(t_opcode), MSG_WAITALL) <= 0) {
        free(paquete);
        return NULL; 
    }

    paquete->buffer = malloc(sizeof(t_buffer));

    if (recv(socket, &(paquete->buffer->size), sizeof(unsigned int), MSG_WAITALL) <= 0) {
        free(paquete->buffer);
        free(paquete);
        return NULL;
    }

    paquete->buffer->stream = malloc(paquete->buffer->size);
    paquete->buffer->offset = 0;
    
    if (recv(socket, paquete->buffer->stream, paquete->buffer->size, MSG_WAITALL) <= 0) {
        free(paquete->buffer->stream);
        free(paquete->buffer);
        free(paquete);
        return NULL;
    }

    return paquete;
}