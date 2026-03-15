/*
** EPITECH PROJECT, 2026
** get_client.c
** File description:
** myftp
*/

#include "ftp_server.h"

client_t *get_client(client_t *head, int socket_fd)
{
    for (client_t *c = head; c; c = c->next) {
        if (c->socket_fd == socket_fd)
            return c;
    }
    return NULL;
}
