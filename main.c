/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/08 22:41:21 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/04 22:16:16 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int ft_strlen1(const char *s, int flag)
{
	int j;
	int size;

	j = 0;
	size = 0;
	while(s[j] && s[j] != '=')
		j++;
	if (flag == 1)
	{
		if (s[j] == '=')
			j++;
		while(s[j])
		{
			size++;
			j++;
		}
	}
	else
		size = j;
	return (size);
}

char *ft_strdup1(const char *s, int flag)
{
	char *str;
	int i;
	int start;

	i = 0;
	start = 0;
	str = (char *)malloc(sizeof(char) * (ft_strlen1(s, flag) + 1));
	if (!str)
		return (NULL);
	if (flag == 0)
	{
		while (s[i] && s[i] != '=')
		{
			str[i] = s[i];
			i++;
		}
	}
	else
	{
		while(s[start] && s[start] != '=')
			start++;
		if (s[start] == '=')
			start++;
		while (s[start])
		{
			str[i] = s[start];
			i++;
			start++;
		}
	}
	str[i] = '\0';
	return (str);
}

void create_node(t_env **l, char *str)
{
	t_env *tmp;
	t_env *new_node;
	tmp = *l;

	new_node = malloc(sizeof(t_env));
	new_node->var = ft_strdup1(str, 0);
	new_node->value = ft_strdup1(str, 1);
	new_node->next = NULL;
	if (*l == NULL)
	{
		*l = new_node;
		return;
	}
	while (tmp->next)
	{
		tmp = tmp->next;
	}
	tmp->next = new_node;
}

t_env *env_to_liste(char **env)
{
	int i;
	t_env *env_liste;

	i = 0;
	env_liste = NULL;
	while(env[i])
	{
		create_node(&env_liste, env[i]);
		i++;
	}
	return (env_liste);
}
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

void replace_last_node(t_env *l)
{
	t_env *tmp = l;
	if (!tmp)
		return;
	while (tmp->next)
		tmp = tmp->next;
	free(tmp->var);
	free(tmp->value);
	tmp->var = strdup("_");
	tmp->value = strdup("/usr/bin/env");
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
		signal(SIGINT, sig_handler);
		signal(SIGQUIT, SIG_IGN); 
		line = readline("minishell$ ");
        if (!line)
			break ;
        if (*line)
		add_history(line);
        tokens = tokenize(line);
        free(line);
        if (!tokens)
        {
			exit_status = 2;
            continue;
        }
        if (check_syntax(tokens))
        {
			free_tokens(tokens);
            exit_status = 2;
            continue;
        }
        // print_tokens(tokens);
        cmds = parse_tokens(tokens,exit_status);
        if (!cmds)
        {
			free_tokens(tokens);
            exit_status = 2;
            continue;
        }
		if (!handle_heredoc(cmds))
		{
			free_tokens(tokens);
       		free_commands(cmds);
			continue ;
		}
        fct(cmds, env_struct);
        // print_commands(cmds);
        free_tokens(tokens);
        free_commands(cmds);
        // exit_status = 0;
    }
    return token_status(0);
}