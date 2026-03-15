/*
** EPITECH PROJECT, 2026
** quit.c
** File description:
** myftp
*/

#include "ftp_server.h"

void quit(ftp_server_t *server, client_t *client, char **args)
{
    (void)server;
    (void)args;
    dprintf(client->socket_fd, "%s", FTP_221_SERVICE_CLOSING);
    delete_client(server, client->socket_fd);
}
