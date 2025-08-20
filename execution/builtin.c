/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 00:20:37 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/20 00:43:08 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int	ft_env(t_env *env)
{
	int	i;

	i = 0;
	while (env)
	{
		if (env->value)
			printf("%s=%s\n", env->var, env->value);
		env = env->next;
	}
	return (0);
}

int	is_builtin(char *cmd)
{
	if (!cmd)
		return (0);
	return (ft_strcmp(cmd, "echo") == 0 || ft_strcmp(cmd, "cd") == 0
		|| ft_strcmp(cmd, "pwd") == 0 || ft_strcmp(cmd, "export") == 0
		|| ft_strcmp(cmd, "unset") == 0 || ft_strcmp(cmd, "env") == 0
		|| ft_strcmp(cmd, "exit") == 0);
}

int	execute_builtin(t_command *liste, t_env_struct *env_struct)
{
	int	exit_status;

	exit_status = 0;
	if (ft_strcmp(liste->argv[0], "echo") == 0)
		exit_status = ft_echo(liste);
	else if (ft_strcmp(liste->argv[0], "pwd") == 0)
		exit_status = get_path(env_struct);
	else if (ft_strcmp(liste->argv[0], "env") == 0)
		exit_status = ft_env(env_struct->env);
	else if (ft_strcmp(liste->argv[0], "export") == 0)
		exit_status = ft_export(liste, env_struct);
	else if (ft_strcmp(liste->argv[0], "unset") == 0)
		exit_status = ft_unset(liste, env_struct);
	else if (ft_strcmp(liste->argv[0], "cd") == 0)
		exit_status = ft_cd(liste, env_struct);
	else if (ft_strcmp(liste->argv[0], "exit") == 0)
		exit_fct(liste);
	// g_status = exit_status;
	return (exit_status);
}
