/*
** EPITECH PROJECT, 2026
** run_server.c
** File description:
** myftp
*/

#include "ftp_server.h"

volatile bool running = true;


static void handle_signal(int sig)
{
    (void)sig;
    running = false;
}

static void process_clients(ftp_server_t *server)
{
    for (unsigned int i = 1; i < MAX_CLIENTS + 1; i++) {
        if (server->fds[i].fd == -1)
            continue;
        if (server->fds[i].revents & (POLLHUP | POLLERR | POLLNVAL)) {
            delete_client(server, server->fds[i].fd);
            continue;
        }
        if (server->fds[i].revents & POLLIN)
            parse_client_command
        (server, get_client(server->clients, server->fds[i].fd));
    }
}

void run_server(ftp_server_t *server)
{
    signal(SIGINT, handle_signal);
    printf("FTP Server starting on port %u ", server->port);
    printf("with root '%s'\n", server->root_path);
    while (running) {
        if (poll(server->fds, MAX_CLIENTS + 1, 350) < 0)
            continue;
        if (server->fds[0].revents & POLLIN)
            set_new_client(server);
        process_clients(server);
    }
}
