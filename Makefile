CC          = cc
CFLAGS      = -Wall -Wextra -Werror -g
INCLUDES    = -I.
LIBS        = -lreadline -ltinfo

NAME        = minishell 
SRCS        = main.c parsing/tokenization.c print.c parsing/parser.c parsing/syntax_error.c  parsing/operators.c parsing/handle.c parsing/garbage_collector.c\
			parsing/free.c  parsing/ft_strjoin.c parsing/libft.c parsing/helpers_lists.c parsing/tokens_utils.c parsing/remove_quotes.c \
			execution/ex.c execution/ft_echo.c execution/ft_exit.c execution/ft_export.c execution/ft_unset.c parsing/expand.c \
			execution/ft_execute.c execution/pipes.c parsing/heredoc.c  execution/lists.c execution/redirection.c execution/util_split.c \
			execution/utils.c execution/cd.c execution/builtin.c execution/pwd.c execution/rebuild_env.c execution/ft_export_help.c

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
