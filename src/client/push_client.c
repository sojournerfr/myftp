/*
** EPITECH PROJECT, 2026
** push_client.c
** File description:
** myftp
*/

#include "ftp_server.h"

void push_client(client_t **head, client_t *client)
{
    if (!head || !client)
        return;
    client->next = *head;
    *head = client;
}
