/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/08 22:41:21 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/20 01:02:33 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sig_handler(int sig)
{
	(void)sig;
	write(2, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 1);
	rl_redisplay();
	// g_status = 130;
	token_status(130);
}

int	handle_global_status(int current_exit_status)
{
	int	exit_status;

	exit_status = current_exit_status;
	if (token_status(-1) == 130)
	{
		exit_status = token_status(130);
		token_status(0);
	}
	return (exit_status);
}

int	process_input_line(char *line, t_env_struct *env_struct, int exit_status)
{
	t_token		*tokens;
	t_command	*cmds;

	tokens = tokenize(line);
	if (!tokens)
		return (token_status(2));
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
	if (!handle_heredoc(cmds))
	{
		tokens = NULL;
		cmds = NULL;
		return (130);
	}
	exit_status = fct(cmds, env_struct);
	return (tokens = NULL, cmds = NULL, exit_status);
}

int	shell_loop(t_env_struct *env_struct)
{
	char	*line;
	int		exit_status;

	exit_status = 0;
	while (1)
	{
		setup_signals();
		line = readline("minishell$ ");
		exit_status = handle_global_status(exit_status);
		if (!line)
		{
			write(2, "exit\n", 5);
			break ;
		}
		if (!*line)
		{
			line = NULL;
			continue ;
		}
		add_history(line);
		exit_status = process_input_line(line, env_struct, exit_status);
	}
	free(line);
	return (exit_status);
}

int	main(int ac, char **av, char **env)
{
	t_env_struct	*env_struct;
	int				exit_status;

	(void)av;
	if (ac != 1)
		return (1);
	env_struct = init_env_struct(env);
	exit_status = shell_loop(env_struct);
	// g_status = exit_status;
	ft_free_all();
	return (exit_status);
}
