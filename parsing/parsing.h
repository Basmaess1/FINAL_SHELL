/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 05:58:14 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/12 10:42:53 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H
# include "../minishell.h"

typedef enum e_token_type
{
	TK_WORD,
	TK_PIPE,
	TK_OR,
	TK_LESS,
	TK_GREAT,
	TK_DGREAT,
	TK_HEREDOC,
	TK_END
}	t_token_type;

typedef struct s_token
{
	int				quote_type;
	char			*value;
	t_token_type	type;
	struct s_token	*next;
}	t_token;

/* Redirection struct */
typedef struct s_redir
{
	t_token_type		type;
	char				*filename;
	struct s_redir		*next;
}	t_redir;

typedef struct s_env				t_env;
typedef struct s_env_struct			t_env_struct;

/* Command struct */
typedef struct s_command
{
	char				**argv;
	t_redir				*in_redir;
	t_redir				*out_redir;
	int					args_nbr;
	struct s_command	*next;
}	t_command;

/* garbage collector struct */
typedef	struct s_gc
{
	void		*ptr;
	struct s_gc *next;
	
}	t_gc;

/*garbage collector*/
t_gc   			*get_head(void);
void			*ft_malloc(size_t size);
void			ft_free_all(void);
/*Tokenization*/
t_token			*tokenize(const char *input);
int				token_status(int set);
/*operators*/
int				ft_isspace(char c);
int				is_redirection(t_token_type type);
int				is_operator(const char *s);
t_token_type	get_operator_type(const char *s);
/*handle*/
void			handle_quoted(const char *input, size_t *i,
					t_token **last, t_token **head);
void			handle_operator(const char *input, size_t *i,
					t_token **last, t_token **head);
void			handle_word(const char *input, size_t *i,
					t_token **last, t_token **head);
/*tokens_utils*/
size_t			get_word_len(const char *input, size_t i);
size_t			get_quote_len(const char *input, size_t i, char quote);
char			*process_mixed_word(const char *input,
					size_t start, size_t len);
/* print */
void			print_tokens(t_token *head);
void			print_commands(t_command *cmd);
void			print_redirs(t_redir *redir);
/*syntax_errors*/
int				check_syntax(t_token *token);
/*print_errors*/
void			put_error(const char *msg);
int				syntax_error(const char *msg, const char *token);
/*libft*/
char			*ft_strdup(const char *s);
size_t			ft_strlen(const char *s);
char			*ft_strndup(const char *s, size_t n);
int				ft_strcmp(const char *s1, const char *s2);
void			ft_putstr_fd(char *s, int fd);
/*ft_strjoin*/
char			*ft_strjoin(char const *s1, char const *s2);
/*free*/
void			free_commands(t_command *cmd);
void			free_tokens(t_token *tokens);
/*removes_quotes*/
void			*ft_memcpy(void *dest, const void *src, size_t n);
char			*remove_quotes(const char *str);
/* Parser */
t_command		*parse_tokens(t_token *tokens, int exit_status);
t_command		*init_command(void);
t_token			*handle_redirection(t_command *cmd,
					t_token *tokens);
t_token			*parse_single_command(t_command *cmd, t_token *tokens,
					int exit_status);
void			add_command_to_list(t_command **head, t_command **curr,
					t_command *cmd);
/*helpers_lists*/
t_redir			*add_redirection(t_redir **redir_list, t_token_type type,
					char *filename);
t_token			*add_token(t_token **last, char *value, t_token_type type);
void			ft_lstadd_back(t_gc *new);
/*expand*/
char			*ft_itoa(int n);
char			*expand_var(const char *arg, int exit_status);
/*heredoc*/
int				ft_isalnum(int c);
int				handle_heredoc(t_command *cmd);
int				single_heredoc(t_redir *red);
char			*random_fct(void);
void			ft_signal(void);
#endif
