/*
** EPITECH PROJECT, 2026
** set_new_client.c
** File description:
** myftp
*/

#include "ftp_server.h"

static bool insert_client(ftp_server_t *server, int client_fd, int slot)
{
    if (slot == -1) {
        close(client_fd);
        return false;
    }
    server->fds[slot].fd = client_fd;
    server->fds[slot].events = POLLIN;
    server->nb_clients++;
    push_client(&server->clients, create_client(client_fd));
    return true;
}

void set_new_client(ftp_server_t *server)
{
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd;
    int slot = -1;

    client_fd = accept(server->socket_fd,
        (struct sockaddr *)&client_addr, &client_len);
    if (client_fd < 0)
        return;
    if (server->nb_clients >= MAX_CLIENTS) {
        close(client_fd);
        return;
    }
    for (int i = 1; i < MAX_CLIENTS + 1; i++)
        if (server->fds[i].fd == -1)
            slot = i;
    if (!insert_client(server, client_fd, slot))
        return;
    write(client_fd, FTP_220_SERVICE_READY, strlen(FTP_220_SERVICE_READY));
}
