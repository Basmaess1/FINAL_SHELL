/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 11:51:58 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/20 10:39:28 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static void	print_pwd_from_env(t_env_struct *env_struct)
{
	t_env_struct	temp;	//added temporary variable to not lose the head
	//you need to use a local variable because you change the value of env
	//when you traverse the linked list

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
