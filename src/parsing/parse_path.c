/*
** EPITECH PROJECT, 2026
** parse_path.c
** File description:
** myftp
*/

#include "ftp_server.h"

char *parse_path(char *arg)
{
    if (!arg) {
        fprintf(stderr, "myftp: invalid path ''\n");
        return NULL;
    }
    if (arg[strlen(arg) - 1] == '/')
        arg[strlen(arg) - 1] = '\0';
    if (!is_directory(arg)) {
        fprintf(stderr, "myftp: invalid path '%s'\n", arg);
        return NULL;
    }
    return arg;
}
