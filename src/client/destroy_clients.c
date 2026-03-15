/*
** EPITECH PROJECT, 2026
** destroy_clients.c
** File description:
** myftp
*/

#include "ftp_server.h"

void destroy_clients(client_t **head)
{
    client_t *current = *head;
    client_t *next = NULL;

    while (current) {
        next = current->next;
        free(current->name);
        close(current->socket_fd);
        free(current);
        current = next;
    }
    *head = NULL;
}
