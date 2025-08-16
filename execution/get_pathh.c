/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_pathh.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 11:46:31 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/13 11:46:31 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static void	handle_stat_error(char *cmd)
{
	if (errno == ENOENT)
	{
		printf("%s: No such file or directory\n", cmd);
		exit(127);
	}
	else if (errno == ENOTDIR)
	{
		printf("%s: Not a directory\n", cmd);
		exit(126);
	}
	else if (errno == EACCES)
	{
		printf("%s: Permission denied\n", cmd);
		exit(126);
	}
	else
		perror(cmd);
}

static int	is_directory_error(char *cmd, struct stat *filestat)
{
	if (S_ISDIR(filestat->st_mode))
	{
		printf("%s: is a directory\n", cmd);
		exit (126);
	}
	return (0);
}

static char	*validate_absolute_path(char *cmd)
{
	struct stat	filestat;

	if (stat(cmd, &filestat) == -1)
	{
		handle_stat_error(cmd);
		return (NULL);
	}
	if (is_directory_error(cmd, &filestat))
		return (NULL);
	if (access(cmd, X_OK) == -1)
	{
		perror(cmd);
		return (NULL);
	}
	return (ft_strdup(cmd));
}

// static char	*test_path_combination(char *dir, char *cmd, char **tmp)
// {
	
// 	return (*tmp);
// }

static char	*search_in_path(char **path_dirs, char *cmd)
{
	int		i;
	char	*tmp;
	struct stat	filestat;
	char		*temp;
	char		*join;

	tmp = NULL;
	i = 0;
	while (path_dirs[i])
	{
		join = NULL;
		temp = ft_strjoin(path_dirs[i], "/");
		if (!temp)
			return (NULL);
		join = ft_strjoin(temp, cmd);
		temp = NULL;
		if (!join)
			return (NULL);
		if (stat(join, &filestat) == 0 && !S_ISDIR(filestat.st_mode)
			&& access(join, F_OK) == 0)
		{
			if (access(join, X_OK) == 0)
				return (join);
			tmp = ft_strdup(join);
		}
		i++;
	}
	return (tmp);
}

char	*get_pathh(t_command *liste, char **env)
{
	char	*path_env;
	char	**path_dirs;

	if (search_for(liste->argv[0]))
		return (validate_absolute_path(liste->argv[0]));
	path_env = ft_getenv(env);
	if (!path_env)
		return (NULL);
	path_dirs = ft_split(path_env, ':');
	if (!path_dirs)
		return (NULL);
	return (search_in_path(path_dirs, liste->argv[0]));
}
