/*
** EPITECH PROJECT, 2026
** create_client.c
** File description:
** myftp
*/

#include "ftp_server.h"

client_t *create_client(int socket_fd)
{
    client_t *client = malloc(sizeof(client_t));

    if (!client)
        return NULL;
    client->name = NULL;
    client->socket_fd = socket_fd;
    client->is_logged = false;
    client->current_dir = strdup("/");
    client->data_fd = -1;
    client->transfer_data = MODE_NONE;
    client->pasv_listen_fd = -1;
    client->active_addr = (struct sockaddr_in){0};
    if (!client->current_dir) {
        free(client);
        return NULL;
    }
    client->next = NULL;
    return client;
}
