/*
** EPITECH PROJECT, 2026
** is_directory.c
** File description:
** myftp
*/

#include "ftp_server.h"

bool is_directory(char *path)
{
    struct stat st;

    if (path == NULL)
        return false;
    if (stat(path, &st) == -1)
        return false;
    if (S_ISDIR(st.st_mode) == true)
        return true;
    return false;
}
