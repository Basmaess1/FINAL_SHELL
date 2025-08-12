/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/08 22:41:21 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/12 12:20:43 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
static int g_status;

void sig_handler(int sig)
{
	(void)sig;
	rl_on_new_line();
	write(2, "\n", 1);
	rl_replace_line("", 1);
	rl_redisplay();
	g_status = 130;
}


char **copy_of_env(char **env)
{
	char **s;
	int i;
	int j;

	i = 0;
	while (env[i])
		i++;
	s = ft_malloc(sizeof(char *) * (i + 1));
	i = 0;
	while(env[i])
	{
		s[i] = ft_strdup(env[i]);
		if (!s[i])
		{
			j = 0;
			while (j < i)
			{
				// free(s[j]);
                s[j] = NULL;
				j++;
			}
			// free(s);
            s = NULL;
			return NULL;
		}
		i++;
	}
	s[i] = NULL;
	return (s);
}

t_env_struct *init_env_struct(char **env)
{
    t_env_struct *env_struct;
    
    env_struct = ft_malloc(sizeof(t_env_struct));
    // if (!env_struct)
    //     return (NULL);
    env_struct->env = env_to_liste(env);
    env_struct->envv = copy_of_env(env);
    return (env_struct);
}

void setup_signals(void)
{
    signal(SIGINT, sig_handler);
    signal(SIGQUIT, SIG_IGN);
}

int handle_global_status(int current_exit_status)
{
    int exit_status = current_exit_status;
    
    if (g_status == 130)
    {
        exit_status = token_status(g_status);
        g_status = 0;
    }
    return (exit_status);
}

int process_input_line(char *line, t_env_struct *env_struct, int exit_status)
{
    t_token *tokens;
    t_command *cmds;

    tokens = tokenize(line);
    if (!tokens)
        return (token_status(2));
    // print_tokens(tokens);
    if (check_syntax(tokens))
    {
        // free_tokens(tokens);
        tokens = NULL;
        return (token_status(2));
    }
    cmds = parse_tokens(tokens, exit_status);
    if (!cmds)
    {
        // free_tokens(tokens);
        tokens = NULL;
        return (token_status(exit_status));
    }
    // print_commands(cmds);
    if (!handle_heredoc(cmds))
    {
        // free_tokens(tokens);
        // free_commands(cmds);
        tokens = NULL;
        cmds = NULL;
        return (exit_status);
    }
    exit_status = fct(cmds, env_struct);
    // free_tokens(tokens);
    // free_commands(cmds);
    tokens = NULL;
    cmds = NULL;
    return (exit_status);
}

int shell_loop(t_env_struct *env_struct)
{
    char *line;
    int exit_status;

	exit_status = 0;
    while (1)
    {
        setup_signals();
        line = readline("minishell$ ");
        if (!line)
            break;
        if (!*line)
        {
            free(line);
            continue;
        }
        exit_status = handle_global_status(exit_status);
        add_history(line);
        exit_status = process_input_line(line, env_struct, exit_status);
    }
    free(line);
    return (exit_status);
}

int main(int ac, char **av, char **env)
{
    t_env_struct *env_struct;
    int exit_status;

    (void)av;
    (void)ac;

    env_struct = init_env_struct(env);
    // if (!env_struct)
    //     return (1);
    exit_status = shell_loop(env_struct);
    printf("exit\n");
    // free(env_struct->env);
    // free(env_struct->envv);
    // free(env_struct);
    ft_free_all();
    return (exit_status);
}

// int main(int ac, char **av, char **env)
// {
// 	char *line;
//     t_token *tokens;
//     t_command *cmds;
//     int exit_status = 0;
//     t_env_struct *env_struct;
//     (void )av;
//     (void )ac;
	
// 	cmds = malloc(sizeof(t_command));
//     env_struct = malloc(sizeof(t_env_struct));
// 	env_struct->env = env_to_liste(env);
// 	env_struct->envv = copy_of_env(env);
//     while (1)
//     {
// 		signal(SIGINT, sig_handler);
// 		signal(SIGQUIT, SIG_IGN);
// 		line = readline("minishell$ ");
//         if (!line)
// 			break ;
// 		if (!*line)
// 			continue;
// 		if(g_status ==130)
// 		{
// 			exit_status = token_status(g_status);
// 			g_status= 0;
// 		}
// 		if (*line)
// 			add_history(line);
//         tokens = tokenize(line);
//         free(line);
//         if (!tokens)
//         {
// 			exit_status = token_status(2);
//             continue;
//         }
//         if (check_syntax(tokens))
//         {
// 			free_tokens(tokens);
//             exit_status = token_status(2);
//             continue;
//         }
//         // print_tokens(tokens);
//         cmds = parse_tokens(tokens,exit_status);
//         if (!cmds)
//         {
// 			free_tokens(tokens);
//             exit_status = token_status(2);
//             continue;
//         }
// 		if (!handle_heredoc(cmds))
// 		{
// 			free_tokens(tokens);
//        		free_commands(cmds);
// 			continue ;
// 		}
//         exit_status = fct(cmds, env_struct);
//         //print_commands(cmds);
//         free_tokens(tokens);
//         free_commands(cmds);
//         //exit_status = token_status(0);
//     }
// 	printf("exit\n");
//     return (exit_status);
// }


// #include "minishell.h"
// static int g_status;
// ////////////
// void sig_handler(int sig)
// {
// 	(void)sig;
// 	rl_on_new_line();
// 	write(2, "\n", 1);
// 	rl_replace_line("", 1);
// 	rl_redisplay();
// 	g_status = 130;
// }


// char **copy_of_env(char **env)
// {
// 	char **s;
// 	int i;
// 	int j;

// 	i = 0;
// 	while (env[i])
// 		i++;
// 	s = malloc(sizeof(char *) * (i + 1));
// 	i = 0;
// 	while(env[i])
// 	{
// 		s[i] = strdup(env[i]);
// 		if (!s[i])
// 		{
// 			j = 0;
// 			while (j < i)
// 			{
// 				free(s[j]);
// 				j++;
// 			}
// 			free(s);
// 			return NULL;
// 		}
// 		i++;
// 	}
// 	s[i] = NULL;
// 	return (s);
// }

// int main(int ac, char **av, char **env)
// {
// 	char *line;
//     t_token *tokens;
//     t_command *cmds;
//     int exit_status = 0;
//     t_env_struct *env_struct;
//     (void )av;
//     (void )ac;
	
// 	cmds = malloc(sizeof(t_command));
//     env_struct = malloc(sizeof(t_env_struct));
// 	env_struct->env = env_to_liste(env);
// 	env_struct->envv = copy_of_env(env);
// 	// replace_last_node(cmds->env);
//     while (1)
//     {
// 		signal(SIGINT, sig_handler);
// 		signal(SIGQUIT, SIG_IGN);
// 		line = readline("minishell$ ");
//         if (!line)
// 			break ;
// 		if (!*line)
// 			continue;
// 		if(g_status ==130)
// 		{
// 			exit_status = token_status(g_status);
// 			g_status= 0;
// 		}
// 		if (*line)
// 			add_history(line);
//         tokens = tokenize(line);
//         free(line);
//         if (!tokens)
//         {
// 			exit_status = token_status(2);
//             continue;
//         }
//         if (check_syntax(tokens))
//         {
// 			free_tokens(tokens);
//             exit_status = token_status(2);
//             continue;
//         }
//         // print_tokens(tokens);
//         cmds = parse_tokens(tokens,exit_status);
//         if (!cmds)
//         {
// 			free_tokens(tokens);
//             exit_status = token_status(2);
//             continue;
//         }
// 		if (!handle_heredoc(cmds))
// 		{
// 			free_tokens(tokens);
//        		free_commands(cmds);
// 			continue ;
// 		}
//         exit_status = fct(cmds, env_struct);
// 		//printf("%d\n", exit_status);
//         //print_commands(cmds);
//         free_tokens(tokens);
//         free_commands(cmds);
//         //exit_status = token_status(0);
//     }
// 	printf("exit\n");
//     return (exit_status);
// }
