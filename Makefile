CC          = cc
CFLAGS      = -Wall -Wextra -Werror -g
INCLUDES    = -I.
LIBS        = -lreadline -ltinfo

NAME        = minishell 
SRCS        = main.c parsing/tokenization.c print.c parsing/parser.c parsing/errors.c \
			parsing/free.c parsing/libft.c parsing/helpers_lists.c \
			execution/ex.c execution/ft_echo.c execution/ft_exit.c execution/ft_export.c execution/ft_unset.c parsing/expand.c \
			execution/ft_execute.c execution/pipes.c parsing/heredoc.c execution/redirection.c

OBJS        = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(INCLUDES) $(OBJS) -o $(NAME) $(LIBS)

%.o: %.c minishell.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

run:
	@make re
	@make clean
	clear

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re