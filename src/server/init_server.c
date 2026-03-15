/*
** EPITECH PROJECT, 2026
** init_server.c
** File description:
** myftp
*/

#include "ftp_server.h"

static bool setup_server(ftp_server_t *server, uint16_t port, char *path)
{
    server->port = port;
    server->root_path = strdup(path);
    if (!server->root_path)
        return false;
    server->socket_fd = create_server_socket(port);
    if (server->socket_fd < 0) {
        free(server->root_path);
        return false;
    }
    for (int i = 1; i <= MAX_CLIENTS; i++) {
        server->fds[i].fd = -1;
        server->fds[i].events = 0;
    }
    server->fds[0].fd = server->socket_fd;
    server->fds[0].events = POLLIN;
    server->nb_clients = 0;
    server->clients = NULL;
    return true;
}

ftp_server_t *init_server(char *arg1, char *arg2)
{
    uint16_t port = 0;
    char *path = NULL;
    ftp_server_t *server = NULL;

    if (!arg1 || !arg2)
        return NULL;
    port = parse_port(arg1);
    path = parse_path(arg2);
    if (!port || !path)
        return NULL;
    server = malloc(sizeof(ftp_server_t));
    if (!server)
        return NULL;
    if (!setup_server(server, port, path)) {
        free(server);
        return NULL;
    }
    return server;
}
