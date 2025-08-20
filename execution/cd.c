/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 21:18:29 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/20 10:44:23 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static t_env	*find_env_var(t_env *env, char *var_name)
{
	t_env	*temp;	//added temporary variable to not lose the head

	temp = env;
	while (temp)
	{
		if (ft_strcmp(temp->var, var_name) == 0)
			return (temp);
		temp = temp->next;
	}
	return (NULL);
}

static void	update_env_value(t_env *env_node, char *new_value)
{
	if (env_node->value)
		env_node->value = NULL;
	env_node->value = ft_strdup(new_value);
}

void	ft_setenv(char *cwd, t_env_struct *env_struct)
{
	t_env	*pwd_node;
	t_env	*oldpwd_node;
	char	*old_path;

	pwd_node = find_env_var(env_struct->env, "PWD");
	if (!pwd_node)
		return ;
	old_path = ft_strdup(pwd_node->value);
	update_env_value(pwd_node, cwd);
	if (old_path)
	{
		oldpwd_node = find_env_var(env_struct->env, "OLDPWD");
		if (oldpwd_node)
			update_env_value(oldpwd_node, old_path);
		old_path = NULL;
	}
}

int	ft_cd(t_command *liste, t_env_struct *env_struct)
{
	char	*cwd;

	// (void)env_struct;	//no need, you use it below
	if (liste->args_nbr == 1)
		return (0);
	if (liste->args_nbr > 2)
	{
		write(2, "cd: too many arguments\n", 23);
		return (1);
	}
	if (chdir(liste->argv[1]) == -1)
	{
		perror("cd");
		return (1);
	}
	cwd = getcwd(NULL, 0);
	if (cwd == NULL)
	{
		ft_putstr_fd("cd : error retrieving current directory: getcwd:"
			"cannot access parent directories: No such file or directory\n", 2);
		return (0);
	}
	ft_setenv(cwd, env_struct);
	free(cwd);
	return (0);
}
