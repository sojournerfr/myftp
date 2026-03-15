/*
** EPITECH PROJECT, 2026
** main.c
** File description:
** myftp
*/

#include "ftp_server.h"

static bool display_help(char *argv[])
{
    for (unsigned int i = 0; argv[i] != NULL; i++) {
        if (!strcmp(argv[i], "-h") || !strcmp(argv[i], "--help")) {
            printf("USAGE: ./myftp port path\n");
            printf("    port is the port number on which the ");
            printf("server socket listens\n");
            printf("    path is the path to the home directory ");
            printf("for the Anonymous user\n");
            return true;
        }
    }
    return false;
}

int main(int argc, char *argv[])
{
    ftp_server_t *server = NULL;

    if (display_help(argv))
        return FTP_SUCCESS;
    if (argc != 3) {
        fprintf(stderr, "USAGE: ./myftp port path\n");
        return FTP_FAILURE;
    }
    server = init_server(argv[1], argv[2]);
    if (!server)
        return FTP_FAILURE;
    run_server(server);
    destroy_server(server);
    return FTP_SUCCESS;
}
