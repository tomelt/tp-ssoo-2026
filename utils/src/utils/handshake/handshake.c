#include "handshake.h"

void mandarHandshake(int socketServidor, uint32_t dato, t_opcode codigo){
    t_paquete* paquete = crear_paquete(codigo);
    adherir_buffer(paquete, sizeof(uint32_t));
    buffer_agregar_uint32(paquete->buffer, dato);
    enviar_paquete(paquete, socketServidor);
}

//Porque solo hay un Kernel scheduler y un solo SWAP entonce no me interesa su codigo de identificación
void mandarHandshakeVacio(int socketServidor, t_opcode codigo){
    t_paquete* paquete = crear_paquete(codigo);
    adherir_buffer(paquete, 0); 
    enviar_paquete(paquete, socketServidor);
    eliminar_paquete(paquete);
}

void mandarHandshakeString(int socketServidor, char* nombre, t_opcode codigo){
    t_paquete* paquete = crear_paquete(codigo);
    uint32_t longitud = strlen(nombre) + 1;
    adherir_buffer(paquete, sizeof(uint32_t) + longitud);
    buffer_agregar_string(paquete->buffer, longitud, nombre);
    enviar_paquete(paquete, socketServidor);
    eliminar_paquete(paquete);
}

void mandarHandshakeMasDeUnParametro(int socketServidor, uint32_t valor, uint32_t otroValor, t_opcode codigo){
    t_paquete* paquete = crear_paquete(codigo);
    adherir_buffer(paquete, sizeof(uint32_t) * 2);
    buffer_agregar_uint32(paquete->buffer, valor);
    buffer_agregar_uint32(paquete->buffer, otroValor);
    enviar_paquete(paquete, socketServidor);
    eliminar_paquete(paquete);
}

void resultadoHandshake(int socketServidor, char* modulo, t_log* loggerModulo){
    int32_t resultado = 0;

    recv(socketServidor, &resultado, sizeof(int32_t), MSG_WAITALL);

    //tal vez hay que comprobar si se hizo bien el recv
    if(resultado == 1){
        log_info(loggerModulo, "HANDSHAKE %s OK", modulo);
    }
    else{
        log_error(loggerModulo, "%s HANDSHAKE ERROR", modulo);
        exit(1);
    }
}