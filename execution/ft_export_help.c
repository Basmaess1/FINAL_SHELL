/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_help.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-08-12 00:31:45 by nbenhssi          #+#    #+#             */
/*   Updated: 2025-08-12 00:31:45 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int is_valid_name(char *args)
{
	int	i;

	if(args[0] == '_' && args[1] == '\0')
		return (1);
	if (!(args[0] == '_' || (args[0] >= 'A' && args[0] <= 'Z') || (args[0] >= 'a' && args[0] <= 'z')))
		return (0);
	i = 1;
	while (args[i] && args[i] != '=')
	{
		if (!(args[i] == '_' || (args[i] >= 'A' && args[i] <= 'Z') || 
			  (args[i] >= 'a' && args[i] <= 'z') || (args[i] >= '0' && args[i] <= '9')))
			return (0);
		i++;
	}
	return (1);
}

void add_back(char *var_name, char *value, t_env **env)
{
	t_env	*tmp;
	t_env	*new_env;
	t_env	*last;

	tmp = *env;
	last = NULL;
	while (tmp)
	{
		if (strcmp(tmp->var, var_name) == 0)
		{
			if (value)
			{
				if (tmp->value)
					tmp->value = NULL;
				tmp->value = ft_strdup(value);
			}
			return ;
		}
		last = tmp;
		tmp = tmp->next;
	}
	new_env = ft_malloc(sizeof(t_env));
	new_env->var = ft_strdup(var_name);
	if (value)
		new_env->value = ft_strdup(value);
	else
		new_env->value = NULL;
	new_env->next = NULL;
	if (*env == NULL)
		*env = new_env;
	else
		last->next = new_env;
}

int	ft_export1(t_command *liste, t_env_struct *env_struct)
{
	int i = 1;
	char *var_name;
	char *var_value;

	while(liste->argv[i])
	{
		var_name = extract_var_name(liste->argv[i]);
		if (is_valid_name(var_name))
		{
			var_value = extract_var_value(liste->argv[i]);
			add_back(var_name, var_value, &env_struct->env);
			if(var_value)
			{
				env_struct->envv = rebuild_envv(env_struct->env);
			}
			if (var_value)
				var_value = NULL;
		}
		else
		{
			printf("export: '%s': not a valid identifier\n", liste->argv[i]);
			return (1);
		}
		i++;
	}
	if (var_name)
		var_name = NULL;
	return (0);
}
