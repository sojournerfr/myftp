/*
** EPITECH PROJECT, 2026
** user.c
** File description:
** myftp
*/

#include "ftp_server.h"

void user(ftp_server_t *server, client_t *client, char **args)
{
    (void)server;
    if (client->name) {
        free(client->name);
        client->name = NULL;
    }
    client->name = strdup(args[1]);
    if (!client->name)
        return;
    dprintf(client->socket_fd, "%s", FTP_331_NEED_PASSWORD);
}
