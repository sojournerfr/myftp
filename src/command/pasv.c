/*
** EPITECH PROJECT, 2026
** pasv.c
** File description:
** myftp
*/

#include "ftp_server.h"

static int bind_pasv_socket(int pasv_fd, uint16_t *port)
{
    struct sockaddr_in addr = {0};
    socklen_t len = sizeof(addr);

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(0);
    if (bind(pasv_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1)
        return -1;
    if (getsockname(pasv_fd, (struct sockaddr *)&addr, &len) == -1)
        return -1;
    *port = ntohs(addr.sin_port);
    return 0;
}

static int create_pasv_socket(uint16_t *port)
{
    int pasv_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (pasv_fd == -1)
        return -1;
    if (bind_pasv_socket(pasv_fd, port) == -1) {
        close(pasv_fd);
        return -1;
    }
    if (listen(pasv_fd, 1) == -1) {
        close(pasv_fd);
        return -1;
    }
    return pasv_fd;
}

static void send_pasv_response(client_t *client, uint16_t port)
{
    struct sockaddr_in addr = {0};
    socklen_t len = sizeof(addr);
    uint8_t *ip = NULL;

    if (getsockname(client->socket_fd, (struct sockaddr *)&addr, &len) == -1) {
        dprintf(client->socket_fd, "%s", FTP_425_NO_DATA_CONNECTION);
        return;
    }
    ip = (uint8_t *)&addr.sin_addr.s_addr;
    dprintf(client->socket_fd, FTP_227_PASSIVE_MODE, ip[0], ip[1], ip[2],
        ip[3], port / 256, port % 256);
}

static void handle_pasv_connection
(client_t *client, int *pasv_fd, uint16_t *port)
{
    if (client->data_fd != -1) {
        close(client->data_fd);
        client->data_fd = -1;
    }
    if (client->pasv_listen_fd != -1) {
        close(client->pasv_listen_fd);
        client->pasv_listen_fd = -1;
    }
    *pasv_fd = create_pasv_socket(port);
    if (*pasv_fd == -1) {
        dprintf(client->socket_fd, "%s", FTP_425_NO_DATA_CONNECTION);
        return;
    }
}

void pasv(ftp_server_t *server, client_t *client, char **args)
{
    int pasv_fd = -1;
    uint16_t port = 0;

    (void)args;
    (void)server;
    handle_pasv_connection(client, &pasv_fd, &port);
    if (pasv_fd == -1)
        return;
    client->pasv_listen_fd = pasv_fd;
    client->transfer_data = MODE_PASSIVE;
    client->data_fd = -1;
    send_pasv_response(client, port);
}
