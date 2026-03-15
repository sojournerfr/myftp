/*
** EPITECH PROJECT, 2026
** destroy_server.c
** File description:
** myftp
*/

#include "ftp_server.h"

void destroy_server(ftp_server_t *server)
{
    if (!server)
        return;
    free(server->root_path);
    if (server->clients)
        destroy_clients(&server->clients);
    free(server);
}
