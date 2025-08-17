CC          = cc
CFLAGS      = -Wall -Wextra -Werror -g
LIBS        = -lreadline

NAME        = minishell 
SRCS        = main.c parsing/tokenization.c print.c parsing/parser.c parsing/syntax_error.c  parsing/operators.c parsing/handle_operator.c parsing/garbage_collector.c\
			 parsing/ft_strjoin.c parsing/libft.c parsing/helpers_lists.c parsing/tokens_utils.c parsing/handle_quotes.c  parsing/remove_quotes.c parsing/handle_word.c \
			execution/ex.c execution/ft_echo.c execution/ft_exit.c execution/ft_export.c execution/ft_unset.c parsing/expand.c parsing/heredoc_util.c \
			execution/ft_execute.c execution/pipes.c parsing/heredoc.c  execution/lists.c execution/redirection.c execution/util_split.c \
			execution/utils.c execution/cd.c execution/builtin.c execution/pwd.c execution/rebuild_env.c execution/ft_export_help.c execution/get_pathh.c execution/ft_execute_help.c \
			execution/pipes_help.c execution/red_help.c

OBJS        = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LIBS)

%.o: %.c minishell.h
	$(CC) $(CFLAGS) -c $< -o $@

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
