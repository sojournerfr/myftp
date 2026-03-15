/*
** EPITECH PROJECT, 2026
** list.c
** File description:
** myftp
*/

#include "ftp_server.h"

static void execute_ls(client_t *client, char *directory)
{
    pid_t pid = fork();

    if (pid == -1) {
        dprintf(client->socket_fd, "%s", FTP_500_BAD_COMMAND);
        return;
    }
    if (pid == 0) {
        dup2(client->data_fd, STDOUT_FILENO);
        close(client->data_fd);
        execlp("ls", "ls", "-la", directory, NULL);
        exit(FTP_SUCCESS);
    }
    close(client->data_fd);
    client->data_fd = -1;
    waitpid(pid, NULL, 0);
    dprintf(client->socket_fd, "%s", FTP_226_CLOSING_CONNECTION);
}

static void handle_list(client_t *client, char *directory)
{
    if (!is_directory(directory)) {
        dprintf(client->socket_fd, "%s", FTP_550_ACTION_ERROR);
        return;
    }
    dprintf(client->socket_fd, "%s", FTP_150_OPENING_CONNECTION);
    if (client->transfer_data == MODE_PASSIVE)
        handle_passive_mode(client);
    else if (client->transfer_data == MODE_ACTIVE)
        handle_active_mode(client);
    execute_ls(client, directory);
}

void list(ftp_server_t *server, client_t *client, char **args)
{
    char *relative_dir = NULL;
    char *absolute_dir = NULL;

    if (!args[1]) {
        absolute_dir = concatenate_path(server->root_path, client->current_dir);
    } else {
        relative_dir = concatenate_path(client->current_dir, args[1]);
        if (!relative_dir)
            return;
        absolute_dir = concatenate_path(server->root_path, relative_dir);
        free(relative_dir);
    }
    if (!absolute_dir)
        return;
    handle_list(client, absolute_dir);
    client->transfer_data = MODE_NONE;
    free(absolute_dir);
}
