##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## myftp
##

SRC     =   src/main.c \
			src/const_values.c \
			src/server/init_server.c \
			src/server/create_control_socket.c \
			src/server/set_new_client.c \
			src/server/run_server.c \
			src/server/destroy_server.c \
			src/client/create_client.c \
			src/client/push_client.c \
			src/client/get_client.c \
			src/client/delete_client.c \
			src/client/destroy_clients.c \
			src/parsing/parse_port.c \
			src/parsing/parse_path.c \
			src/parsing/parse_client_command.c \
			src/utils/my_str_to_word_array.c \
			src/utils/free_array.c \
			src/utils/handle_active_mode.c \
			src/utils/handle_passive_mode.c \
			src/utils/concatenate_path.c \
			src/utils/is_directory.c \
			src/utils/is_file.c \
			src/command/user.c \
			src/command/pass.c \
			src/command/quit.c \
			src/command/help.c \
			src/command/noop.c \
			src/command/cdup.c \
			src/command/cwd.c \
			src/command/dele.c \
			src/command/list.c \
			src/command/pasv.c \
			src/command/port.c \
			src/command/pwd.c \
			src/command/retr.c \
			src/command/stor.c \

CC     =   epiclang

OBJ     =   $(SRC:.c=.o)

NAME    =   myftp

CFLAGS = -Wextra -Wall -I ./include/

.SILENT:

all:    $(NAME)

$(NAME):    $(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(CFLAGS)
	@echo "[OK] Binary '$(NAME)' compiled successfully."

clean:
	rm -f $(OBJ)
	@echo "[INFO] Object files removed."

fclean: clean
	rm -f $(NAME)
	@echo "[INFO] Binary '$(NAME)' removed."

re: fclean all
	@echo "[INFO] Project rebuilt successfully."