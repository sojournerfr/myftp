/*
** EPITECH PROJECT, 2026
** stor.c
** File description:
** myftp
*/

#include "ftp_server.h"

static void transfer_file(client_t *client, int fd)
{
    char buffer[FTP_BUFFER_SIZE];
    ssize_t bytes_read;

    bytes_read = read(client->data_fd, buffer, FTP_BUFFER_SIZE);
    while (bytes_read > 0) {
        write(fd, buffer, bytes_read);
        bytes_read = read(client->data_fd, buffer, FTP_BUFFER_SIZE);
    }
    close(fd);
    close(client->data_fd);
    client->data_fd = -1;
    dprintf(client->socket_fd, "%s", FTP_226_CLOSING_CONNECTION);
}

static void open_and_write(client_t *client, char *file)
{
    int fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (fd < 0) {
        dprintf(client->socket_fd, "%s", FTP_550_ACTION_ERROR);
        close(client->data_fd);
        client->data_fd = -1;
        return;
    }
    transfer_file(client, fd);
}

void handle_stor(client_t *client, char *file)
{
    dprintf(client->socket_fd, "%s", FTP_150_OPENING_CONNECTION);
    if (client->transfer_data == MODE_PASSIVE)
        handle_passive_mode(client);
    else if (client->transfer_data == MODE_ACTIVE)
        handle_active_mode(client);
    if (client->data_fd < 0) {
        dprintf(client->socket_fd, "%s", FTP_425_NO_DATA_CONNECTION);
        return;
    }
    open_and_write(client, file);
}

void stor(ftp_server_t *server, client_t *client, char **args)
{
    char *relative_path = concatenate_path(client->current_dir, args[1]);
    char *absolute_path = NULL;

    if (!relative_path)
        return;
    absolute_path = concatenate_path(server->root_path, relative_path);
    free(relative_path);
    if (!absolute_path)
        return;
    handle_stor(client, absolute_path);
    client->transfer_data = MODE_NONE;
    free(absolute_path);
}
