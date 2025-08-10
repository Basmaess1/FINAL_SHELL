/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/08 22:41:21 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/09 06:52:29 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

////////////
void sig_handler(int sig)
{
	(void)sig;
	rl_on_new_line();
	write(2, "\n", 1);
	rl_replace_line("", 1);
	rl_redisplay();
	token_status(130);//bdl jaafar
}

void	ft_signal(void)
{
	signal(SIGINT, sig_handler);
	signal(SIGQUIT, SIG_IGN);
}

char **copy_of_env(char **env)
{
	char **s;
	int i;
	int j;

	i = 0;
	while (env[i])
		i++;
	s = malloc(sizeof(char *) * (i + 1));
	i = 0;
	while(env[i])
	{
		s[i] = strdup(env[i]);
		if (!s[i])
		{
			j = 0;
			while (j < i)
			{
				free(s[j]);
				j++;
			}
			free(s);
			return NULL;
		}
		i++;
	}
	s[i] = NULL;
	return (s);
}

int main(int ac, char **av, char **env)
{
	char *line;
    t_token *tokens;
    t_command *cmds;
    int exit_status = 0;
    t_env_struct *env_struct;
    (void )av;
    (void )ac;
	
	cmds = malloc(sizeof(t_command));
    env_struct = malloc(sizeof(t_env_struct));
	env_struct->env = env_to_liste(env);
    //  while(cmds->env)
    // {
    //     printf("%s\n", cmds->env->var);
    //     printf("%s\n", cmds->env->value);
    //     cmds->env = cmds->env->next;
    // }
    // exit(1);
	env_struct->envv = copy_of_env(env);
	// replace_last_node(cmds->env);
    while (1)
    {
		ft_signal();
		line = readline("minishell$ ");
        if (!line)
			break ;
		if (!*line)
			continue;
        if (*line)
			add_history(line);
        tokens = tokenize(line);
        free(line);
        if (!tokens)
        {
			exit_status = tokens_status(2);
            continue;
        }
        if (check_syntax(tokens))
        {
			free_tokens(tokens);
            exit_status = token_status(2);
            continue;
        }
        // print_tokens(tokens);
        cmds = parse_tokens(tokens,exit_status);
        if (!cmds)
        {
			free_tokens(tokens);
            exit_status = token_status(2);
            continue;
        }
		if (!handle_heredoc(cmds))
		{
			free_tokens(tokens);
       		free_commands(cmds);
			continue ;
		}
        fct(cmds, env_struct);
        //print_commands(cmds);
        free_tokens(tokens);
        free_commands(cmds);
        exit_status = token_status(0);
    }
	printf("exit\n");
    return (exit_status);
}
