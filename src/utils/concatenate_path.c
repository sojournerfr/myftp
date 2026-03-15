/*
** EPITECH PROJECT, 2026
** concatenate_path.c
** File description:
** myftp
*/

#include "ftp_server.h"

char *concatenate_path(char *str1, char *str2)
{
    char *path = NULL;
    char *sep = (str1[strlen(str1) - 1] != '/' && str2[0] != '/') ? "/" : "";

    if (str1[strlen(str1) - 1] == '/' && str2[0] == '/')
        str2++;
    path = malloc(strlen(str1) + strlen(sep) + strlen(str2) + 1);
    if (!path)
        return NULL;
    strcpy(path, str1);
    strcat(path, sep);
    strcat(path, str2);
    return path;
}
