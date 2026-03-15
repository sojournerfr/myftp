/*
** EPITECH PROJECT, 2026
** is_file.c
** File description:
** myftp
*/

#include "ftp_server.h"

bool is_file(const char *path)
{
    struct stat st;

    if (stat(path, &st) != 0)
        return false;
    if (!S_ISREG(st.st_mode))
        return false;
    if (access(path, F_OK | R_OK | W_OK) != 0)
        return false;
    return true;
}
