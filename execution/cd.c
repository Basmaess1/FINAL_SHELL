/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-08-12 00:21:23 by nbenhssi          #+#    #+#             */
/*   Updated: 2025-08-12 00:21:23 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

void	ft_setenv(char *cwd, t_env_struct *env_struct)
{
	t_env	*env;
	char	*old_path;

	env = env_struct->env;
	old_path = NULL;
	while (env)
	{
		if (ft_strcmp(env->var, "PWD") == 0)
		{
			old_path = ft_strdup(env->value);
			env->value = NULL;
			env->value = ft_strdup(cwd);
			break ;
		}
		env = env->next;
	}
	if (old_path)
	{
		env = env_struct->env;
		while (env)
		{
			if (ft_strcmp(env->var, "OLDPWD") == 0)
			{
				env->value = NULL;
				env->value = old_path;
				break ;
			}
			env = env->next;
		}
	}
}

void	cd(t_command *liste, t_env_struct *env_struct)
{
	char	*cwd;

	if (chdir(liste->argv[1]) == -1)
	{
		perror("chdir");
		return ;
	}
	cwd = getcwd(NULL, 0);
	ft_setenv(cwd, env_struct);
	free(cwd);
}
