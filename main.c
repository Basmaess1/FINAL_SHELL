/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/08 22:41:21 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/16 23:12:09 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
int g_status = 0;

void sig_handler(int sig)
{
	(void)sig;
	write(1, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 1);
	rl_redisplay();
	g_status = 130;
}



int handle_global_status(int current_exit_status)
{
    int exit_status;
    
    exit_status = current_exit_status;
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
        tokens = NULL;
        return (token_status(2));
    }
    cmds = parse_tokens(tokens, exit_status);
    if (!cmds)
    {
        tokens = NULL;
        return (token_status(2));
    }
    // print_commands(cmds);
    if (!handle_heredoc(cmds))
    {
        tokens = NULL;
        cmds = NULL;
        return (130);
    }
    exit_status = fct(cmds, env_struct);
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
    exit_status = shell_loop(env_struct);
    g_status = exit_status;
    write(1, "exit\n", 5);
    ft_free_all();
    return (g_status);
}



