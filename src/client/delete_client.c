/*
** EPITECH PROJECT, 2026
** delete_client.c
** File description:
** myftp
*/

#include "ftp_server.h"

static void delete_client_fd(ftp_server_t *server, int socket_fd)
{
    for (int i = 1; i < MAX_CLIENTS + 1; i++) {
        if (server->fds[i].fd == socket_fd) {
            server->fds[i].fd = -1;
            server->nb_clients--;
            break;
        }
    }
}

static void remove_client_from_list(
    ftp_server_t *server, client_t *current, client_t *prev)
{
    if (prev)
        prev->next = current->next;
    else
        server->clients = current->next;
    free(current->name);
    delete_client_fd(server, current->socket_fd);
    close(current->socket_fd);
    free(current);
}

void delete_client(ftp_server_t *server, int socket_fd)
{
    client_t *current = server->clients;
    client_t *prev = NULL;

    if (!server->clients)
        return;
    while (current) {
        if (current->socket_fd != socket_fd) {
            prev = current;
            current = current->next;
            continue;
        }
        remove_client_from_list(server, current, prev);
        return;
    }
}
