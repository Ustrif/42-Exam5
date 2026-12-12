NAME= a.out
CFLAGS= -Wall -Wextra -Werror -fsanitize=address -g3
CFLAG= -Wall -Wextra -Werror -g3
FILES= *.c

all: fclean
	gcc $(CFLAGS) $(FILES) -o $(NAME) && clear && echo 'sdxddssaaww' | ./$(NAME) 5 5 0 | cat -e

debug: fclean
	gcc $(CFLAG) $(FILES) -o $(NAME) && clear && valgrind ./$(NAME) 5 5 0 <input | cat -e

make re: fclean
	gcc $(CFLAG) $(FILES) -o $(NAME) && clear

fclean:
	rm -rf $(NAME)