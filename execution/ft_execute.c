/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_execute.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 00:27:25 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/19 22:01:11 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static void	handle_cmd_path_error(char *cmd_path, char *cmd_name, char **lst)
{
	char	*tmp;

	(void)cmd_path;
	if (!ft_getenv(lst))
	{
		tmp = ft_strjoin(cmd_name, CMD_NO_SUCH_FILE);
		write(2, tmp, ft_strlen(tmp));
		ft_free_all();
		exit(127);
	}
	else if (!cmd_path)
	{
		tmp = ft_strjoin(cmd_name, CMD_NOT_FOUND);
		write(2, tmp, ft_strlen(tmp));
		ft_free_all();
		exit(127);
	}
}

static void	execute_child_process(char *cmd_path, char **argv, char **envv)
{
	char	*tmp;

	signal(SIGQUIT, SIG_DFL);
	signal(SIGINT, SIG_DFL);
	execve(cmd_path, argv, envv);
	if (errno == EACCES)
	{
		tmp = ft_strjoin(argv[0], CMD_PERM_DENIED);
		write(2, tmp, ft_strlen(tmp));
		ft_free_all();
		exit(126);
	}
	else if (errno == ENOENT)
	{
		tmp = ft_strjoin(argv[0], CMD_NO_SUCH_FILE);
		write(2, tmp, ft_strlen(tmp));
		ft_free_all();
		exit(127);
	}
	else
	{
		perror(argv[0]);
		ft_free_all();
		exit(2);
	}
}

static int	handle_signal_termination(int status)
{
	int	sig;

	sig = WTERMSIG(status);
	if (sig == SIGINT)
		write(2, "\n", 1);
	else if (sig == SIGQUIT)
		write(2, "Quit (core dumped)\n", 19);
	return (128 + sig);
}

static int	wait_for_child(pid_t pid)
{
	int	status;

	waitpid(pid, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	else if (WIFSIGNALED(status))
		return (handle_signal_termination(status));
	return (1);
}

int	ft_execute_command(t_command *liste, t_env_struct *env_struct)
{
	char	*cmd_path;
	pid_t	pid;

	signal(SIGINT, SIG_IGN);
	pid = fork();
	if (pid == 0)
	{
		cmd_path = get_pathh(liste, env_struct->envv);
		handle_cmd_path_error(cmd_path, liste->argv[0], env_struct->envv);
		execute_child_process(cmd_path, liste->argv, env_struct->envv);
	}
	else if (pid > 0)
	{
		return (cmd_path = NULL, wait_for_child(pid));
	}
	else
	{
		cmd_path = NULL;
		perror("fork");
		return (1);
	}
	return (0);
}
