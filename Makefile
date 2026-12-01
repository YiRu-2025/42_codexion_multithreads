NAME = codexion
CC = cc -Wall -Wextra -Werror -pthread
SRC = main.c mutex.c parse_arg.c

all:
	${CC} ${NAME}

clean:

fclean: clean

re: fclean all