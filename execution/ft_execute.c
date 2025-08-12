/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_execute.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-08-12 00:27:25 by nbenhssi          #+#    #+#             */
/*   Updated: 2025-08-12 00:27:25 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

char	*ft_getenv(char **env)
{
	int	i;

	i = 0;
	while(env[i])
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
	return dest;
}

int	search_for(char *cmd)
{
	int	i;

	i =0;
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

char	*get_pathh(t_command *liste,char **env, int *flag)
{
	struct stat fileStat;
	char *path_env;
	char **str;
	char *temp;
	char *join;
	int i;

	i = 0;
	if (search_for(liste->argv[0]))
	{
		if (stat(liste->argv[0], &fileStat) == -1)
		{
			*flag = 1;
			if (errno == ENOENT)
				printf("%s: No such file or directory\n", liste->argv[0]);
			else if (errno == ENOTDIR)
				printf("%s: Not a directory\n", liste->argv[0]);
			else
				perror("stat");
			return NULL;
		}
		if (S_ISDIR(fileStat.st_mode))
		{
			*flag = 1;
			printf("%s: is a directory\n", liste->argv[0]);
			return NULL;
		}
		if (access(liste->argv[0], X_OK) == -1)
		{
			perror(liste->argv[0]);
			return NULL;
		}
		return ft_strdup(liste->argv[0]);
	}
	path_env = ft_getenv(env);
	if (!path_env)
		return NULL;
	str = ft_split(path_env, ':');
	if (!str)
	{
		return NULL;
	}
	while(str[i])
	{
		temp = ft_strjoin(str[i], "/");
		if (!temp)
		{
			// ft_free_split(str);
			str = NULL;
			return NULL;
		}
		join = ft_strjoin(temp, liste->argv[0]);
		// free(temp);
		temp = NULL;
		if (!join)
		{
			// ft_free_split(str);
			str = NULL;
			return NULL;
		}
		if (stat(join, &fileStat) == 0 && !S_ISDIR(fileStat.st_mode) &&
			access(join, X_OK) == 0)
		{
			// ft_free_split(str);
			str = NULL;
			return (join);
		}
		// free(join);
		join = NULL;
		i++;
	}
	// ft_free_split(str);
	str = NULL;
	return NULL;
}

int ft_execute_command(t_command *liste, t_env_struct *env_struct)
{
	char    *cmd_path;
	int status = 0;
	pid_t pid;
	int flag =0;

	cmd_path = get_pathh(liste, env_struct->envv, &flag);
	if(!cmd_path && flag == 0)
	{
		printf("%s: command not found\n", liste->argv[0]);
		return 127;
	}
	else
		return 126;
	signal(SIGINT, SIG_IGN);
	pid = fork();
	if (pid == 0)
	{
		signal(SIGQUIT, SIG_DFL);
		signal(SIGINT, SIG_DFL);
		if (execve(cmd_path, liste->argv, env_struct->envv) == -1)
		{
			perror("execve");
			// free(cmd_path);
			// cmd_path = NULL;
			ft_free_all();
			if(errno == EACCES)
				exit(126);
			else
				exit(127);
		}
	}
	else if (pid > 0)
	{
		// free(cmd_path);
		cmd_path = NULL;
		waitpid(pid, &status, 0);
		if (WIFEXITED(status))
		{
			return (WEXITSTATUS(status));
		}
		else if (WIFSIGNALED(status))
		{
			int sig = WTERMSIG(status);
			if (sig == SIGINT)
			{
				write(1, "\n", 1);				
			}
			else if (sig == SIGQUIT)
			{
				write(1, "Quit (core dumped)\n", 19);
			}
			return (128 + sig);
		}
		return (1);
	}
	else
	{
		// free(cmd_path);
		cmd_path = NULL;
		perror("fork");
		return (1);
	}
	return(0);
}