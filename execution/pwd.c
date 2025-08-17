/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 11:51:58 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/16 20:55:02 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static void	print_pwd_from_env(t_env_struct *env_struct)
{
	int	i;

	i = 0;
	while (env_struct->envv[i])
	{
		if (ft_strncmp(env_struct->envv[i], "PWD=", 4) == 0)
		{
			printf("%s\n", env_struct->envv[i] + 4);
			return ;
		}
		i++;
	}
}

int	get_path(t_env_struct *env_struct)
{
	char	*path;

	path = getcwd(NULL, 0);
	if (path)
	{
		printf("%s\n", path);
		free(path);
		return (0);
	}
	else
	{
		print_pwd_from_env(env_struct);
		return (0);
	}
	return (1);
}
