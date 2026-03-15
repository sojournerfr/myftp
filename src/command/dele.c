/*
** EPITECH PROJECT, 2026
** dele.c
** File description:
** myftp
*/

#include "ftp_server.h"

void dele(ftp_server_t *server, client_t *client, char **args)
{
    char *realtive_file = concatenate_path(client->current_dir, args[1]);
    char *absolute_file = concatenate_path(server->root_path, realtive_file);

    free(realtive_file);
    if (!absolute_file)
        return;
    if (!is_file(absolute_file)) {
        dprintf(client->socket_fd, "%s", FTP_550_ACTION_ERROR);
        free(absolute_file);
        return;
    }
    if (remove(absolute_file) == -1) {
        dprintf(client->socket_fd, "%s", FTP_550_ACTION_ERROR);
        free(absolute_file);
        return;
    }
    dprintf(client->socket_fd, "%s", FTP_250_ACTION_SUCCESS);
    free(absolute_file);
}
