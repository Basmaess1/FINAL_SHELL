/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_help.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 00:31:45 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/18 20:05:59 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int	is_valid_name(char *args)
{
	int	i;

	if (args[0] == '_' && args[1] == '\0')
		return (1);
	if (!(args[0] == '_' || (args[0] >= 'A' && args[0] <= 'Z')
			|| (args[0] >= 'a' && args[0] <= 'z')))
		return (0);
	i = 1;
	while (args[i] && args[i] != '=')
	{
		if (!(args[i] == '_' || (args[i] >= 'A' && args[i] <= 'Z')
				|| (args[i] >= 'a' && args[i] <= 'z')
				|| (args[i] >= '0' && args[i] <= '9')))
			return (0);
		i++;
	}
	return (1);
}

static t_env	*find_or_create_env(char *var_name, t_env **env)
{
	t_env	*tmp;
	t_env	*last;
	t_env	*new_env;

	tmp = *env;
	last = NULL;
	while (tmp && ft_strcmp(tmp->var, var_name) != 0)
	{
		last = tmp;
		tmp = tmp->next;
	}
	if (tmp)
		return (tmp);
	new_env = ft_malloc(sizeof(t_env));
	new_env->var = ft_strdup(var_name);
	new_env->value = NULL;
	new_env->next = NULL;
	if (!*env)
		*env = new_env;
	else
		last->next = new_env;
	return (new_env);
}

void	add_back(char *var_name, char *value, t_env **env)
{
	t_env	*env_node;

	env_node = find_or_create_env(var_name, env);
	if (value)
	{
		if (env_node->value)
			env_node->value = NULL;
		env_node->value = ft_strdup(value);
	}
}

static int	process_export_arg(char *arg, t_env_struct *env_struct)
{
	char	*var_name;
	char	*var_value;

	var_name = extract_var_name(arg);
	if (!is_valid_name(var_name))
	{
		ft_putstr_fd("export: ", 2);
		ft_putstr_fd(arg, 2);
		ft_putstr_fd("': not a valid identifier\n", 2);
		var_name = NULL;
		return (1);
	}
	var_value = extract_var_value(arg);
	add_back(var_name, var_value, &env_struct->env);
	if (var_value)
		env_struct->envv = rebuild_envv(env_struct->env);
	var_name = NULL;
	var_value = NULL;
	return (0);
}

int	ft_export1(t_command *liste, t_env_struct *env_struct)
{
	int	i;
	int	exit_status;

	i = 1;
	exit_status = 0;
	while (liste->argv[i])
	{
		if (process_export_arg(liste->argv[i], env_struct))
			exit_status = 1;
		i++;
	}
	return (exit_status);
}
