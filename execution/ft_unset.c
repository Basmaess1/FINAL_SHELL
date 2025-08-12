/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-08-12 00:35:50 by nbenhssi          #+#    #+#             */
/*   Updated: 2025-08-12 00:35:50 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

void	ft_unset_var(t_env **env, char *var_name)
{
	t_env	*current;
	t_env	*prev;

	current = *env;
	prev = NULL;
	while (current)
	{
		if (ft_strcmp(current->var, var_name) == 0)
		{
			if (prev == NULL)
				*env = current->next;
			else
				prev->next = current->next;
			current->var = NULL;
			current->value = NULL;
			current = NULL;
			return;
		}
		prev = current;
		current = current->next;
	}
}

void	ft_unset(t_command *liste, t_env_struct *env_struct)
{
	int i;

	i = 1;
	while (i < liste->args_nbr)
	{
		if (is_valid_name(liste->argv[i]))
		{
			ft_unset_var(&env_struct->env, liste->argv[i]);
			env_struct->envv = NULL;
			env_struct->envv = rebuild_envv(env_struct->env);
		}
		else
		{
			// check if in the bash same
			printf("unset: '%s': not a valid identifier\n", liste->argv[i]);
		}
		i++;
	}
}

