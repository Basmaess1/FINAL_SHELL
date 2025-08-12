/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lists.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 03:00:58 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/11 23:15:57 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

void	create_node(t_env **l, char *str)
{
	t_env	*tmp;
	t_env	*new_node;

	tmp = *l;
	new_node = ft_malloc(sizeof(t_env));
	new_node->var = ft_strdup1(str, 0);
	new_node->value = ft_strdup1(str, 1);
	new_node->next = NULL;
	if (*l == NULL)
	{
		*l = new_node;
		return;
	}
	while (tmp->next)
	{
		tmp = tmp->next;
	}
	tmp->next = new_node;
}

t_env	*env_to_liste(char **env)
{
	int		i;
	t_env	*env_liste;

	i = 0;
	env_liste = NULL;
	while(env[i])
	{
		create_node(&env_liste, env[i]);
		i++;
	}
	return (env_liste);
}

void	replace_last_node(t_env *l)
{
	t_env *tmp;

	tmp = l;
	if (!tmp)
		return;
	while (tmp->next)
		tmp = tmp->next;
	free(tmp->var);
	free(tmp->value);
	tmp->var = strdup("_");
	tmp->value = strdup("/usr/bin/env");
}
