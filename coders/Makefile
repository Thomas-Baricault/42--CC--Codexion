NAME	= codexion

CC		= cc
FLAGS	= -Wall -Wextra -Werror -pthread

FILES	=	coder.c \
			coder_actions.c \
			dongle.c \
			dongle_actions.c \
			errors.c \
			main.c \
			monitor.c \
			mutint.c \
			simu.c \
			utils.c
SRCS	= $(addprefix src/, $(FILES))
OBJS	= $(addprefix obj/, $(FILES:.c=.o))

$(NAME): $(OBJS)
	$(CC) $(FLAGS) -o $(NAME) $(OBJS)

obj/%.o: src/%.c | obj
	$(CC) $(FLAGS) -o $@ -c $< -Iinclude

obj:
	mkdir obj

all: $(NAME)

clean:
	rm -dfr obj

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
