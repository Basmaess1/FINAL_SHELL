/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_execute.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 00:27:25 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/16 17:30:31 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

char	*ft_strchr(const char *s, int c)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return ((char *)(&s[i]));
		i++;
	}
	if (s[i] == c)
		return ((char *)(&s[i]));
	return (NULL);
}
char	*ft_getenv(char **env)
{
	int	i;

	i = 0;
	while (env[i])
	{
		if (strncmp(env[i], "PATH=", 5) == 0)
		{
			return (&env[i][5]);
		}
		i++;
	}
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

// void	ft_putstr_fd(char *s, int fd)
// {
// 	int	i;

// 	i = 0;
// 	if (!s)
// 	{
// 		return ;
// 	}
// 	if (fd < 0)
// 		return ;
// 	while (s[i])
// 	{
// 		write(fd, &s[i], 1);
// 		i++;
// 	}
// }

static void	handle_cmd_path_error(char *cmd_path, char *cmd_name, char **lst)
{
	(void)cmd_path;
	if (!ft_getenv(lst))
	{
		write(2, "No such file or directory\n", 26);
		write(2, cmd_name, ft_strlen(cmd_name));
		//printf("%s: No such file or directory\n", cmd_name);//hado bdlehom  write ela 9bal dok test extra
		ft_free_all();
		exit(127);
	}
	else if (!cmd_path && !(*cmd_name))
	{
		write(2, cmd_name, ft_strlen(cmd_name));
		write(2, ": command not found\n", 21);
		//printf("%s: command not found\n", cmd_name);//hta hade
		ft_free_all();
		exit(127);
		// if (errno == EACCES)
		// {
		// 	printf("%s: Permission denied\n", cmd_name);
		// 	exit(126);
		// }
		// else if (errno == ENOENT)c
		// {
		// 	printf("%s: No such file or directory\n", cmd_name);
		// 	exit(127);
		// }
	}
}


static void	execute_child_process(char *cmd_path, char **argv, char **envv)
{
	signal(SIGQUIT, SIG_DFL);
	signal(SIGINT, SIG_DFL);
	execve(cmd_path, argv, envv);
	if (errno == EACCES)
	{
		write(1, argv[0], ft_strlen(argv[0]));
		write(1, ": ermission denied\n", 18);
		ft_free_all();
		exit(126);
	}
	else if (errno == ENOENT)
	{
		write(1, argv[0], ft_strlen(argv[0]));
		write(1, "No such file or directory\n", 26);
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
	// int		flag;
	//int		error_code;

	// if (error_code != 0)
	// 	return (error_code);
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
