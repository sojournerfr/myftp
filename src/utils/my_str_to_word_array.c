/*
** EPITECH PROJECT, 2026
** split_command.c
** File description:
** myftp
*/

#include "ftp_server.h"

char **my_str_to_word_array(char *str, char *delimiters)
{
    char **array = NULL;
    char *token = NULL;
    int count = 0;

    token = strtok(str, delimiters);
    while (token != NULL) {
        array = realloc(array, sizeof(char *) * (count + 2));
        array[count] = strdup(token);
        count++;
        token = strtok(NULL, delimiters);
    }
    if (array)
        array[count] = NULL;
    return array;
}
