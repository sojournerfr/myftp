/*
** EPITECH PROJECT, 2026
** free_array.c
** File description:
** myftp
*/

#include "ftp_server.h"

void free_array(char **array)
{
    if (!array)
        return;
    for (int i = 0; array[i]; i++)
        free(array[i]);
    free(array);
}
