/*
** EPITECH PROJECT, 2026
** parse_port.c
** File description:
** myftp
*/

#include "ftp_server.h"

uint16_t parse_port(char *arg)
{
    unsigned long val = 0;
    char *endptr = NULL;

    val = strtoul(arg, &endptr, 10);
    if (*endptr != '\0' || val > 65535) {
        fprintf(stderr, "myftp: invalid port number '%s'\n", arg);
        return 0;
    }
    return (uint16_t)val;
}
