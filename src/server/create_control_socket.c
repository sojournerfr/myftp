/*
** EPITECH PROJECT, 2026
** create_control_socket.c
** File description:
** myftp
*/

#include "ftp_server.h"

static bool set_socket_options(int fd)
{
    int opt = 1;

    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1)
        return false;
    return true;
}

static bool bind_socket(int fd, uint16_t port)
{
    struct sockaddr_in addr;

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);
    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) == -1)
        return false;
    return true;
}

int create_server_socket(uint16_t port)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);

    if (fd == -1)
        return -1;
    if (!set_socket_options(fd) || !bind_socket(fd, port)
        || (listen(fd, 10) == -1)) {
        close(fd);
        return -1;
    }
    return fd;
}
