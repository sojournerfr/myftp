/*
** EPITECH PROJECT, 2026
** ftp_server.h
** File description:
** myftp
*/

#ifndef FTP_SERVER_H
    #define FTP_SERVER_H

    #define FTP_SUCCESS 0
    #define FTP_FAILURE 84

    #define FTP_BUFFER_SIZE 512

    #define MAX_CLIENTS 1023

    #include <stdint.h>
    #include <stdlib.h>
    #include <stdio.h>
    #include <string.h>
    #include <stdbool.h>
    #include <stdlib.h>
    #include <unistd.h>
    #include <signal.h>
    #include <fcntl.h>
    #include <poll.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <dirent.h>
    #include <sys/wait.h>
    #include <sys/stat.h>

extern const char FTP_DEFAULT_LOGIN[];
extern const char FTP_DEFAULT_PASSWORD[];

extern const char FTP_150_OPENING_CONNECTION[];
extern const char FTP_200_RESPONSE[];
extern const char FTP_214_HELP[];
extern const char FTP_220_SERVICE_READY[];
extern const char FTP_221_SERVICE_CLOSING[];
extern const char FTP_226_CLOSING_CONNECTION[];
extern const char FTP_227_PASSIVE_MODE[];
extern const char FTP_230_USER_LOGGED[];
extern const char FTP_250_ACTION_SUCCESS[];
extern const char FTP_257_PATHNAME[];
extern const char FTP_331_NEED_PASSWORD[];
extern const char FTP_425_NO_DATA_CONNECTION[];
extern const char FTP_500_BAD_COMMAND[];
extern const char FTP_501_SYNTAX_ERROR[];
extern const char FTP_503_BAD_SEQUENCE[];
extern const char FTP_530_NOT_LOGGED[];
extern const char FTP_550_ACTION_ERROR[];

typedef enum {
    MODE_NONE,
    MODE_PASSIVE,
    MODE_ACTIVE
} data_mode_t;

typedef struct client_s
{
    char *name;
    bool is_logged;
    int socket_fd;
    int data_fd;
    int pasv_listen_fd;
    struct sockaddr_in active_addr;
    data_mode_t transfer_data;
    char *current_dir;
    struct client_s *next;
} client_t;

typedef struct ftp_server_s
{
    uint16_t port;
    char *root_path;
    int socket_fd;
    unsigned int nb_clients;
    client_t *clients;
    struct pollfd fds[MAX_CLIENTS + 1];
} ftp_server_t;

typedef struct command_s
{
    char *fnt_name;
    void (*handler)(ftp_server_t *server, client_t *client, char **args);
    bool need_auth;
    bool need_connection;
    unsigned int min_args;
    unsigned int max_args;
} command_t;


// PARSING

uint16_t parse_port(char *arg);
char *parse_path(char *arg);
void parse_client_command(ftp_server_t *server, client_t *client);

// SERVER

ftp_server_t *init_server(char *arg1, char *arg2);
int create_server_socket(uint16_t port);
void run_server(ftp_server_t *server);
void destroy_server(ftp_server_t *server);
void set_new_client(ftp_server_t *server);

// CLIENT

client_t *create_client(int socket_fd);
void push_client(client_t **head, client_t *client);
void delete_client(ftp_server_t *server, int socket_fd);
client_t *get_client(client_t *head, int socket_fd);
void destroy_clients(client_t **head);

// UTILS

char **my_str_to_word_array(char *str, char *delimiters);
void free_array(char **array);
char *concatenate_path(char *str1, char *str2);
bool is_directory(char *path);
bool is_file(const char *path);
void handle_active_mode(client_t *client);
void handle_passive_mode(client_t *client);

// COMMANDS

void help(ftp_server_t *server, client_t *client, char **args);
void user(ftp_server_t *server, client_t *client, char **args);
void pass(ftp_server_t *server, client_t *client, char **args);
void noop(ftp_server_t *server, client_t *client, char **args);
void quit(ftp_server_t *server, client_t *client, char **args);

void pasv(ftp_server_t *server, client_t *client, char **args);
void port(ftp_server_t *server, client_t *client, char **args);

void cdup(ftp_server_t *server, client_t *client, char **args);
void cwd(ftp_server_t *server, client_t *client, char **args);
void pwd(ftp_server_t *server, client_t *client, char **args);

void list(ftp_server_t *server, client_t *client, char **args);
void dele(ftp_server_t *server, client_t *client, char **args);

void retr(ftp_server_t *server, client_t *client, char **args);
void stor(ftp_server_t *server, client_t *client, char **args);

#endif /* !FTP_SERVER_H */
