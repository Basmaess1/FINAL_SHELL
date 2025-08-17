/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lists.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 03:00:58 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/16 20:54:39 by nbenhssi         ###   ########.fr       */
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
		return ;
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
	while (env[i])
	{
		create_node(&env_liste, env[i]);
		i++;
	}
	return (env_liste);
}

void	replace_last_node(t_env *l)
{
	t_env	*tmp;

	tmp = l;
	if (!tmp)
		return ;
	while (tmp->next)
		tmp = tmp->next;
	tmp->var = NULL;
	tmp->value = NULL;
	tmp->var = ft_strdup("_");
	tmp->value = ft_strdup("/usr/bin/env");
}

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	if (n == 0)
		return (0);
	while (i < n && s1[i] && s2[i] && s1[i] == s2[i])
	{
		i++;
	}
	if (i == n)
		return (0);
	return ((unsigned char)s1[i] - (unsigned char )s2[i]);
}
