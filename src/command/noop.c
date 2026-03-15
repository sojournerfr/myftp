/*
** EPITECH PROJECT, 2026
** noop.c
** File description:
** myftp
*/

#include "ftp_server.h"

void noop(ftp_server_t *server, client_t *client, char **args)
{
    (void)args;
    (void)server;
    dprintf(client->socket_fd, FTP_200_RESPONSE, "NOOP");
}
