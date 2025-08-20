/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 11:51:58 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/20 05:47:45 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static void	print_pwd_from_env(t_env_struct *env_struct)
{
	while (env_struct->env)
	{
		if (ft_strcmp(env_struct->env->var, "PWD") == 0)
		{
			printf("%s\n", env_struct->env->value);
			return ;
		}
		env_struct->env= env_struct->env->next;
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
		printf("arfoud\n\n\n\n");
		print_pwd_from_env(env_struct);
		return (0);
	}
	return (1);
}
