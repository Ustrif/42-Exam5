NAME=bsq
CFLAGS= -Wall -Wextra -Werror -g3 -fsanitize=address
CFLAG= -Wall -Wextra -Werror -g3
FILES= *.c

all: fclean
	gcc $(CFLAGS) $(FILES) -o $(NAME) && clear && ./bsq maps/map*

debug: fclean
	gcc $(CFLAG) $(FILES) -o $(NAME) && clear && valgrind ./bsq maps/map*

fclean:
	rm -rf bsq

re:
	gcc $(CFLAGS) $(FILES) -o $(NAME) && clear

.PHONY: all debug fclean re 