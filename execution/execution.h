/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 23:26:26 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/12 23:26:26 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTION_H
# define EXECUTION_H

# include "../minishell.h"

# define CMD_NOT_FOUND ": command not found\n"
# define CMD_NO_SUCH_FILE ": No such file or directory\n"
# define CMD_PERM_DENIED ": Permission denied\n"
# define CMD_NOT_VALID ": not a valid identifier\n"
# define CMD_NOT_DIR ": Not a directory\n"
# define CMD_IS_DIR ": Is a directory\n"

typedef struct s_token		t_token;

typedef enum e_token_type	t_token_type;

/* Redirection struct */
typedef struct s_redir		t_redir;

typedef struct s_env{
	char			*var;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef struct s_env_struct{
	t_env	*env;
	char	**envv;
}t_env_struct;

/* Command struct */
typedef struct s_command	t_command;
/*rebuild_env*/
char			**rebuild_envv(t_env *env);
char			**copy_of_env(char **env);
t_env_struct	*init_env_struct(char **env);
/*lists*/
void			create_node(t_env **l, char *str);
t_env			*env_to_liste(char **env);
void			replace_last_node(t_env *l);
int				ft_strncmp(const char *s1, const char *s2, size_t n);
/*util_split*/
char			**ft_split(const char *s, char c);
/*utils*/
int				ft_strlen1(const char *s, int flag);
char			*ft_strdup1(const char *s, int flag);
void			setup_signals(void);
/*pipe*/
int				pipe_time(t_command *liste, t_env_struct *t);
/* pipes_help */
int				pipe_nbr(t_command *liste);
void			setup_child_pipes(int prev_fd, int *fd, int has_next);
/*ft_echo*/
int				check_n(t_command *liste, int *flag);
int				ft_echo(t_command *liste);
/*ft_exit*/
int				exit_fct(t_command *liste);
/*ft_export*/
int				ft_export(t_command *liste, t_env_struct *env_struct);
int				is_valid_name(char *args);
int				ft_export1(t_command *liste, t_env_struct *env_struct);
char			*extract_var_name(char *arg);
char			*extract_var_value(char *arg);
char			*ft_strrchr(const char *s, int c);
/*ft_unset*/
int				ft_unset(t_command *liste, t_env_struct *t);
/*ex*/
int				fct(t_command *liste, t_env_struct *t);
/* builtin */
int				is_builtin(char *cmd);
int				execute_builtin(t_command *liste, t_env_struct *env_struct);
/*execute*/
int				ft_execute_command(t_command *liste, t_env_struct *env);
/*redirection*/
int				execute_single_with_redirections(t_command *cmd,
					t_env_struct *env_struct);
/* redirections */
int				handle_output_redirection(t_command *cmd);
int				handle_input_redirection(t_command *cmd);
/* cd */
int				ft_cd(t_command *liste, t_env_struct *env_struct);
/* pwd */
int				get_path(t_env_struct *env_struct);
/* get_path */
char			*get_pathh(t_command *liste, char **env);
int				search_for(char *cmd);
/* ft_execute_help */
char			*ft_getenv(char **env);
char			*create_full_path(char *dir, char *cmd);
char			*ft_strchr(const char *s, int c);
int				search_for(char *cmd);
/**/
void			child_process(t_command *cmd, t_env_struct *env_struct,
					int prev_fd, int *fd);
/* ft_execute */
void			execute_command(t_command *cmd, t_env_struct *env_struct);
/* red_help */
t_redir			*create_redirection(t_token_type type, char *file);
int				inthandle_input_redirection(t_command *cmd);
int				has_redirections(t_command *cmd);
void			ft_strcat(char *dest, char *src);
char			*ft_strcpy(char *dest, const char *src);

#endif