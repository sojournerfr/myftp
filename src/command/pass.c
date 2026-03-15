/*
** EPITECH PROJECT, 2026
** pass.c
** File description:
** myftp
*/

#include "ftp_server.h"

void pass(ftp_server_t *server, client_t *client, char **args)
{
    (void)server;
    if (client->name && !strcmp(FTP_DEFAULT_LOGIN, client->name) && !args[1]) {
        client->is_logged = true;
        dprintf(client->socket_fd, "%s", FTP_230_USER_LOGGED);
        return;
    }
    dprintf(client->socket_fd, "%s", FTP_530_NOT_LOGGED);
}
