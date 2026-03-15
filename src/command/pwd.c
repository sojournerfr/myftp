/*
** EPITECH PROJECT, 2026
** pwd.c
** File description:
** myftp
*/

#include "ftp_server.h"

void pwd(ftp_server_t *server, client_t *client, char **args)
{
    (void)args;
    (void)server;
    dprintf(client->socket_fd, FTP_257_PATHNAME, client->current_dir);
}
