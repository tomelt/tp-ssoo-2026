#include "sockets.h"

int iniciar_cliente(char* ip, char* puerto) {
    int err, socket_cliente;

    struct addrinfo hints, *server_info;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    err = getaddrinfo(ip, puerto, &hints, &server_info);

    if (err) {
        return -1;
    }

    socket_cliente = socket(server_info->ai_family, server_info->ai_socktype, server_info->ai_protocol);


    if (connect(socket_cliente, server_info->ai_addr, server_info->ai_addrlen)) {
        perror("Error en connect");
        exit(EXIT_FAILURE);
    }
    
    freeaddrinfo(server_info);

    return socket_cliente;
}

int iniciar_server(char* puerto) {
    int err, socket_server;

    struct addrinfo hints, *server_info;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    err = getaddrinfo(NULL, puerto, &hints, &server_info);
    
    if (err) {
        return -1;
    }

    socket_server = socket(server_info->ai_family, server_info->ai_socktype, server_info->ai_protocol);

    setsockopt(socket_server, SOL_SOCKET, SO_REUSEPORT, &(int){1}, sizeof(int));
    bind(socket_server, server_info->ai_addr, server_info->ai_addrlen);

    listen(socket_server, SOMAXCONN);

    freeaddrinfo(server_info);

    return socket_server;
}

int esperar_cliente(t_log* logger, char* name, int socket_server) {
    int socket_cliente = accept(socket_server, NULL, NULL);
    if(socket_cliente != -1) {
        log_info(logger, "Se conecto un cliente a %s", name);
    }
    return socket_cliente;
}

void handshake_cliente(int socket_server, t_log* logger) {
    int32_t HANDSHAKE = 1;
    int32_t handshake_result = 0;

    send(socket_server, &HANDSHAKE, sizeof(int32_t), 0);
    recv(socket_server, &handshake_result, sizeof(int32_t), MSG_WAITALL);

    if (handshake_result) {
        log_info(logger, "Handshake exitoso");
    } else {
        log_error(logger, "Handshake fallido");
        abort();
    }
}

void handshake_server(int socket_cliente, t_log* logger) {
    int32_t RESULT_OK = 1;
    int32_t RESULT_ERROR = 0;
    int32_t handshake;

    recv(socket_cliente, &handshake, sizeof(int32_t), MSG_WAITALL);

    if (handshake) {
        log_info(logger, "Conexion recibida, confirmando.");
        send(socket_cliente, &RESULT_OK, sizeof(int32_t), 0);
    } else {
        log_error(logger, "Conexion erronea, informando al cliente.");
        send(socket_cliente, &RESULT_ERROR, sizeof(int32_t), 0);
    }
}

