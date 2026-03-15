/*
** EPITECH PROJECT, 2026
** port.c
** File description:
** myftp
*/

#include "ftp_server.h"

static int parse_port_arg(char *arg, struct sockaddr_in *addr)
{
    unsigned int h1;
    unsigned int h2;
    unsigned int h3;
    unsigned int h4;
    unsigned int p1;
    unsigned int p2;

    if (sscanf(arg, "%u,%u,%u,%u,%u,%u", &h1, &h2, &h3, &h4, &p1, &p2) != 6)
        return -1;
    addr->sin_family = AF_INET;
    addr->sin_port = htons(p1 * 256 + p2);
    addr->sin_addr.s_addr = htonl((h1 << 24) | (h2 << 16) | (h3 << 8) | h4);
    return 0;
}

void port(ftp_server_t *server, client_t *client, char **args)
{
    (void)server;
    if (!args[1] || parse_port_arg(args[1], &client->active_addr) == -1) {
        dprintf(client->socket_fd, "%s", FTP_501_SYNTAX_ERROR);
        return;
    }
    if (client->pasv_listen_fd != -1) {
        close(client->pasv_listen_fd);
        client->pasv_listen_fd = -1;
    }
    client->transfer_data = MODE_ACTIVE;
    client->data_fd = -1;
    dprintf(client->socket_fd, FTP_200_RESPONSE, "PORT");
}
