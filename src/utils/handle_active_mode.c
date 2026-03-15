/*
** EPITECH PROJECT, 2026
** handle_active_mode.c
** File description:
** myftp
*/

#include "ftp_server.h"

void handle_active_mode(client_t *client)
{
    client->data_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client->data_fd != -1)
        connect(client->data_fd,
            (struct sockaddr *)&client->active_addr,
            sizeof(client->active_addr));
}
