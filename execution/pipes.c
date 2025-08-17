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

void	set(int	*interrupted, int *final_status, int flag)
{
	*interrupted = 1;
	if (flag == 0)
		*final_status = 130;
	else
		*final_status = 131;
}

static int	wait_all_processes(int *pid, int num_procs, int last_pid)
{
	int (status), (final_status), (interrupted), (i), (sig);
	i = 0;
	interrupted = 0;
	status = 0;
	final_status = 0;
	while (i < num_procs)
	{
		if (waitpid(pid[i], &status, 0) == pid[i])
		{
			if (WIFSIGNALED(status))
			{
				sig = WTERMSIG(status);
				if (sig == SIGINT)
					set(&interrupted, &final_status, 0);
				else if (sig == SIGQUIT)
					set(&interrupted, &final_status, 1);
			}
			else if (WIFEXITED(status) && pid[i] == last_pid && !interrupted)
				final_status = WEXITSTATUS(status);
		}
		i++;
	}
	if (interrupted)
		write(1, "\n", 1);
	return (final_status);
}

int	pipe_time(t_command *liste, t_env_struct *env_struct)
{
	t_command	*current;
	int			fd[2];
	int			*pid;
	int			num_procs;

	int (i), (last_pid), (prev_fd);
	i = 0;
	current = liste;
	num_procs = pipe_nbr(current);
	pid = ft_malloc(num_procs * sizeof(int));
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
	return (wait_all_processes(pid, num_procs, last_pid));
}
