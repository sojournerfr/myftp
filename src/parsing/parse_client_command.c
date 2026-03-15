/*
** EPITECH PROJECT, 2026
** parse_client_command.c
** File description:
** myftp
*/

#include "ftp_server.h"

const command_t commands[] = {
    {"USER", &user, false, false, 1, 1},
    {"PASS", &pass, false, false, 0, 1},
    {"NOOP", &noop, false, false, 0, 0},
    {"HELP", &help, false, false, 0, 1},
    {"STOR", &stor, true, true, 1, 1},
    {"RETR", &retr, true, true, 1, 1},
    {"PWD", &pwd, true, false, 0, 0},
    {"PORT", &port, true, false, 1, 1},
    {"PASV", &pasv, true, false, 0, 0},
    {"LIST", &list, true, true, 0, 1},
    {"DELE", &dele, true, false, 1, 1},
    {"CWD", &cwd, true, false, 1, 1},
    {"CDUP", &cdup, true, false, 0, 0},
    {"QUIT", &quit, false, false, 0, 0},
    {NULL, NULL, false, false, 0, 0}
};

static void handle_error
(ftp_server_t *server, client_t *client, const command_t *command, char **args)
{
    unsigned int nb_args = 0;

    if (command->need_auth && !client->is_logged) {
        dprintf(client->socket_fd, "%s", FTP_530_NOT_LOGGED);
        return;
    }
    if (command->need_connection && client->transfer_data == MODE_NONE) {
        dprintf(client->socket_fd, "%s", FTP_425_NO_DATA_CONNECTION);
        return;
    }
    for (nb_args = 0; args[nb_args + 1] != NULL; nb_args++);
    if (nb_args >= command->min_args && nb_args <= command->max_args) {
        command->handler(server, client, args);
        return;
    }
    dprintf(client->socket_fd, "%s", FTP_501_SYNTAX_ERROR);
}

static void handle_command(ftp_server_t *server, client_t *client, char **args)
{
    if (!args || !args[0]) {
        dprintf(client->socket_fd, "%s", FTP_500_BAD_COMMAND);
        return;
    }
    for (int i = 0; commands[i].fnt_name != NULL; i++) {
        if (strcmp(args[0], commands[i].fnt_name) == 0) {
            handle_error(server, client, &commands[i], args);
            return;
        }
    }
    dprintf(client->socket_fd, "%s", FTP_500_BAD_COMMAND);
}

static void split_command(ftp_server_t *server, client_t *client, char *line)
{
    char *saveptr = NULL;
    char *token = strtok_r(line, "\r\n", &saveptr);
    char **args = NULL;
    char *copy = NULL;

    while (token != NULL) {
        copy = strdup(token);
        args = my_str_to_word_array(copy, " ");
        handle_command(server, client, args);
        free_array(args);
        free(copy);
        token = strtok_r(NULL, "\r\n", &saveptr);
    }
}

void parse_client_command(ftp_server_t *server, client_t *client)
{
    char buffer[FTP_BUFFER_SIZE];
    int bytes_read = 0;

    if (!client)
        return;
    bytes_read = read(client->socket_fd, buffer, sizeof(buffer) - 1);
    if (bytes_read <= 0) {
        delete_client(server, client->socket_fd);
        return;
    }
    buffer[bytes_read] = '\0';
    if (strlen(buffer) >= 2 && buffer[strlen(buffer) - 2] != '\r'
        && buffer[strlen(buffer) - 1] != '\n') {
        dprintf(client->socket_fd, "%s", FTP_500_BAD_COMMAND);
        return;
    }
    split_command(server, client, buffer);
}
