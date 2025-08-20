/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 11:51:58 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/20 13:46:19 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static void	print_pwd_from_env(t_env_struct *env_struct)
{
	t_env_struct	temp;

	temp = *env_struct;
	while (temp.env)
	{
		if (ft_strcmp(temp.env->var, "PWD") == 0)
		{
			printf("%s\n", temp.env->value);
			return ;
		}
		temp.env = temp.env->next;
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
