/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_help.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 01:05:43 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/19 13:06:20 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int	pipe_nbr(t_command *liste)
{
	t_command	*l;
	int			i;

	l = liste;
	i = 0;
	while (l)
	{
		l = l->next;
		i++;
	}
	return (i);
}

void	setup_child_pipes(int prev_fd, int *fd, int has_next)
{
	if (prev_fd != -1)
	{
		dup2(prev_fd, STDIN_FILENO);
		close(prev_fd);
	}
	if (has_next)
	{
		close(fd[0]);
		dup2(fd[1], STDOUT_FILENO);
		close(fd[1]);
	}
}

void	fail_execve(char	*cmd_path)
{
	perror(cmd_path);
	ft_free_all();
	if (errno == EACCES)
		exit(126);
	else
		exit(127);
}

void	execute_command(t_command *cmd, t_env_struct *env_struct)
{
	char	*cmd_path;
	int		builtin_status;

	if (!cmd->argv || !cmd->argv[0])
	{
		ft_free_all();
		exit(0);
	}
	if (is_builtin(cmd->argv[0]))
	{
		builtin_status = execute_builtin(cmd, env_struct);
		ft_free_all();
		exit(builtin_status);
	}
	cmd_path = get_pathh(cmd, env_struct->envv);
	if (!cmd_path)
	{
		ft_putstr_fd(ft_strjoin(cmd->argv[0], CMD_MSG), 2);
		// write(2, cmd->argv[0], ft_strlen(cmd->argv[0]));
		// write(2, ": command not found\n", 20);
		ft_free_all();
		exit(127);
	}
	execve(cmd_path, cmd->argv, env_struct->envv);
	fail_execve(cmd_path);
}

void	child_process(t_command *cmd, t_env_struct *env_struct,
						int prev_fd, int *fd)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	setup_child_pipes(prev_fd, fd, cmd->next != NULL);
	if (cmd->in_redir && handle_input_redirection(cmd) == -1)
	{
		ft_free_all();
		exit(1);
	}
	if (cmd->out_redir && handle_output_redirection(cmd) == -1)
	{
		ft_free_all();
		exit(1);
	}
	execute_command(cmd, env_struct);
}
