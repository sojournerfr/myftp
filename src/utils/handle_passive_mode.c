/*
** EPITECH PROJECT, 2026
** handle_passive_mode.c
** File description:
** myftp
*/

#include "ftp_server.h"

void handle_passive_mode(client_t *client)
{
    struct sockaddr_in addr = {0};
    socklen_t len = sizeof(addr);

    client->data_fd = accept(client->pasv_listen_fd,
        (struct sockaddr *)&addr, &len);
    close(client->pasv_listen_fd);
    client->pasv_listen_fd = -1;
}
