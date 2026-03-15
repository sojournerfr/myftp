/*
** EPITECH PROJECT, 2026
** retr.c
** File description:
** myftp
*/

#include "ftp_server.h"

static void execute_retr(client_t *client, int fd)
{
    char buffer[1024 + 1] = {'\0'};
    ssize_t nread = read(fd, buffer, 1024);

    while (nread > 0) {
        if (write(client->data_fd, buffer, nread) == -1)
            return;
        memset(buffer, '\0', 1024);
        nread = read(fd, buffer, 1024);
    }
    dprintf(client->socket_fd, "%s", FTP_226_CLOSING_CONNECTION);
}

static void handle_retr(client_t *client, char *file)
{
    int fd_file = open(file, O_RDONLY);

    if (fd_file == -1) {
        dprintf(client->socket_fd, "%s", FTP_550_ACTION_ERROR);
        return;
    }
    dprintf(client->socket_fd, "%s", FTP_150_OPENING_CONNECTION);
    if (client->transfer_data == MODE_PASSIVE)
        handle_passive_mode(client);
    else if (client->transfer_data == MODE_ACTIVE)
        handle_active_mode(client);
    execute_retr(client, fd_file);
    close(fd_file);
    close(client->data_fd);
    client->data_fd = -1;
}

void retr(ftp_server_t *server, client_t *client, char **args)
{
    char *relative_path = concatenate_path(client->current_dir, args[1]);
    char *absolute_path = NULL;

    if (!relative_path)
        return;
    absolute_path = concatenate_path(server->root_path, relative_path);
    free(relative_path);
    if (!absolute_path)
        return;
    handle_retr(client, absolute_path);
    client->transfer_data = MODE_NONE;
    free(absolute_path);
}
