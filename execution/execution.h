#ifndef EXECUTION_H
#define EXECUTION_H

#include "../minishell.h"

typedef struct s_token t_token;

/* Redirection struct */
typedef struct s_redir t_redir;

typedef struct s_env{
	char *var;
	char *value;
	struct s_env *next;
}	t_env;

typedef struct s_env_struct{
	t_env *env;
	char **envv;
}t_env_struct;


/* Command struct */
typedef struct s_command t_command;

/////execution
void	fct(t_command *liste, t_env_struct *t);
void    ft_echo(t_command *liste);
void	exit_fct(t_command *liste);
void	ft_export(t_env	*env);
void	ft_export1(t_command *liste, t_env_struct *t);
void	ft_unset(t_command *liste, t_env_struct *t);
void    ft_execute_command(t_command *liste, t_env_struct *env);
char	*ft_strcat(char *dest, char *src);
int		is_valid_name(char *args);
void    free_envv(char **envv);
char    **rebuild_envv(t_env *env);
void	pipe_time(t_command *liste, t_env_struct *t);
int		is_builtin(char *cmd);
void	execute_builtin(t_command *liste, t_env_struct *env_struct);
char	**ft_split(const char *s, char c);
void	execute_single_with_redirections(t_command *cmd, t_env_struct *env_struct);
int		has_redirections(t_command *cmd);
int 	handle_output_redirection(t_command *cmd);
int 	handle_input_redirection(t_command *cmd);

#endif