/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 11:49:22 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/13 11:49:22 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static int	handle_wait_status(int status)
{
	int	sig;

	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
	{
		sig = WTERMSIG(status);
		if (sig == SIGINT)
		{
			write(2, "\n", 1);
			return (0);
		}
		else if (sig == SIGQUIT)
			write(2, "Quit (core dumped)\n", 19);
		return (128 + sig);
	}
	return (0);
}

static int	fork_and_execute(t_command *cmd, t_env_struct *env_struct,
								int prev_fd, int *fd)
{
	pid_t	pid;

	signal(SIGINT, SIG_IGN);
	pid = fork();
	if (pid == -1)
		return (perror("fork"), -1);
	if (pid == 0)
		child_process(cmd, env_struct, prev_fd, fd);
	return (pid);
}

static void	manage_pipes(int *prev_fd, int *fd, int has_next)
{
	if (*prev_fd != -1)
		close(*prev_fd);
	if (has_next)
	{
		close(fd[1]);
		*prev_fd = fd[0];
	}
}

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

int	pipe_time(t_command *liste, t_env_struct *env_struct)
{
	t_command	*current;
	int			fd[2];
	int			*pid;

	int (i), last_pid, status, prev_fd;
	i = 0;
	current = liste;
	pid = ft_malloc(pipe_nbr(current) * sizeof(int));
	prev_fd = -1;
	while (current)
	{
		if (current->next && pipe(fd) == -1)
			return (perror("pipe"), 1);
		pid[i] = fork_and_execute(current, env_struct, prev_fd, fd);
		if (pid[i] == -1)
			return (1);
		manage_pipes(&prev_fd, fd, current->next != NULL);
		last_pid = pid[i];
		current = current->next;
		i++;
	}
	waitpid(last_pid, &status, 0);
	while (wait(NULL) > 0)
		;
	return (handle_wait_status(status));
}
