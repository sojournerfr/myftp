/*
** EPITECH PROJECT, 2026
** cdup.c
** File description:
** myftp
*/

#include "ftp_server.h"

void cdup(ftp_server_t *server, client_t *client, char **args)
{
    char *last_slash = NULL;

    (void)server;
    (void)args;
    if (!strcmp(client->current_dir, "/")) {
        dprintf(client->socket_fd, "%s", FTP_550_ACTION_ERROR);
        return;
    }
    last_slash = strrchr(client->current_dir, '/');
    if (!last_slash)
        return;
    if (last_slash == client->current_dir)
        client->current_dir[1] = '\0';
    else
        *last_slash = '\0';
    dprintf(client->socket_fd, "%s", FTP_250_ACTION_SUCCESS);
}
