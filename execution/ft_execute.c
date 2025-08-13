/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_execute.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 00:27:25 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/13 11:39:24 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

char	*ft_getenv(char **env)
{
	int	i;

	i = 0;
	while (env[i])
	{
		if (strcmp(env[i], "PATH"))
			return (env[i]);
		i++;
	}
	return (NULL);
}

char	**ft_free_split(char **res)
{
	int	i;

	i = 0;
	if (!res)
		return (NULL);
	while (res[i])
		free (res[i++]);
	free(res);
	return (NULL);
}

char	*ft_strcat(char *dest, char *src)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (dest[i])
		i++;
	while (src[j])
	{
		dest[i] = src[j];
		i++;
		j++;
	}
	dest[i] = '\0';
	return (dest);
}

int	search_for(char *cmd)
{
	int	i;

	i = 0;
	if (!cmd)
		return (0);
	while (cmd[i])
	{
		if (cmd[i] == '/')
			return (1);
		i++;
	}
	return (0);
}

static int	handle_cmd_path_error(char *cmd_path, int flag, char *cmd_name)
{
	if (!cmd_path && flag == 0)
	{
		printf("%s: command not found\n", cmd_name);
		return (127);
	}
	else if (!cmd_path)
		return (126);
	return (0);
}

static void	execute_child_process(char *cmd_path, char **argv, char **envv)
{
	signal(SIGQUIT, SIG_DFL);
	signal(SIGINT, SIG_DFL);
	if (execve(cmd_path, argv, envv) == -1)
	{
		perror("execve");
		ft_free_all();
		if (errno == EACCES)
			exit(126);
		else
			exit(127);
	}
}

static int	handle_signal_termination(int status)
{
	int	sig;

	sig = WTERMSIG(status);
	if (sig == SIGINT)
		write(1, "\n", 1);
	else if (sig == SIGQUIT)
		write(1, "Quit (core dumped)\n", 19);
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
	int		flag;
	int		error_code;

	flag = 0;
	cmd_path = get_pathh(liste, env_struct->envv, &flag);
	error_code = handle_cmd_path_error(cmd_path, flag, liste->argv[0]);
	if (error_code != 0)
		return (error_code);
	signal(SIGINT, SIG_IGN);
	pid = fork();
	if (pid == 0)
		execute_child_process(cmd_path, liste->argv, env_struct->envv);
	else if (pid > 0)
	{
		return (free(cmd_path), wait_for_child(pid));
	}
	else
	{
		free(cmd_path);
		perror("fork");
		return (1);
	}
	return (0);
}
