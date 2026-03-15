/*
** EPITECH PROJECT, 2026
** cwd.c
** File description:
** myftp
*/

#include "ftp_server.h"

static bool set_new_cwd(client_t *client, char **args)
{
    char *new_current_dir = concatenate_path(client->current_dir, args[1]);

    if (!new_current_dir)
        return false;
    if (client->current_dir)
        free(client->current_dir);
    client->current_dir = new_current_dir;
    dprintf(client->socket_fd, "%s", FTP_250_ACTION_SUCCESS);
    return true;
}

void cwd(ftp_server_t *server, client_t *client, char **args)
{
    char *absolute_cwd =
        concatenate_path(server->root_path, client->current_dir);
    char *absolute_directory = concatenate_path(absolute_cwd, args[1]);

    free(absolute_cwd);
    if (!absolute_directory)
        return;
    if (!is_directory(absolute_directory)) {
        free(absolute_directory);
        dprintf(client->socket_fd, "%s", FTP_550_ACTION_ERROR);
        return;
    }
    free(absolute_directory);
    set_new_cwd(client, args);
}
