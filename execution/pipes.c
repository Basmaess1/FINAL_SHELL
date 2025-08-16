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

static void	setup_child_pipes(int prev_fd, int *fd, int has_next)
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

static void	execute_command(t_command *cmd, t_env_struct *env_struct)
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
		write(2, cmd->argv[0], ft_strlen(cmd->argv[0]));
		write(2, ": command not found\n", 20);
		ft_free_all();
		exit(127);
	}
	execve(cmd_path, cmd->argv, env_struct->envv);
	perror(cmd_path);
	ft_free_all();
	if (errno == EACCES)
		exit(126);
	else
		exit(127);
}

static void	child_process(t_command *cmd, t_env_struct *env_struct,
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

int pipe_nbr(t_command *liste)
{
	t_command *l = liste;
	int i = 0;
	while(l)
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
	// int k=0;
	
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
	// while (k <= i)
	// {
	// 	waitpid(pid[i], &status, 0);
	// 	k++;
	// }
	// waitpid(last_pid, &status, 0);
	// return (handle_wait_status(status));
}

// int	pipe_time(t_command *liste, t_env_struct *env_struct)
// {
// 	t_command	*current;
// 	int			prev_fd;
// 	int			fd[2];
// 	int			status;
// 	pid_t		last_pid;
// 	pid_t		pid;

// 	current = liste;
// 	prev_fd = -1;
// 	last_pid = -1;
	
// 	while (current)
// 	{
// 		if (current->next && pipe(fd) == -1)
// 			return (perror("pipe"), 1);
// 		pid = fork_and_execute(current, env_struct, prev_fd, fd);
// 		if (pid == -1)
// 			return (1);
// 		last_pid = pid;
// 		manage_pipes(&prev_fd, fd, current->next != NULL);
// 		current = current->next;
// 	}
// 	waitpid(last_pid, &status, 0);
// 	while (waitpid(-1, NULL, WNOHANG) > 0)
// 		;
// 	return (handle_wait_status(status));
// }

