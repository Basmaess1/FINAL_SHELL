/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 19:58:30 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/16 11:23:10 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int	ft_export(t_command *liste, t_env_struct *env_struct)
{
	t_env	*tmp;
	int		exit_status;

	exit_status = 0;
	if (liste->args_nbr > 1)
		exit_status = ft_export1(liste, env_struct);
	else
	{
		tmp = env_struct->env;
		while (tmp)
		{
			if (tmp->value)
				printf("declare -x %s=\"%s\"\n", tmp->var, tmp->value);
			else
				printf("declare -x %s\n", tmp->var);
			tmp = tmp->next;
		}
	}
	return (exit_status);
}

char	*extract_var_name(char *arg)
{
	int		i;
	int		j;
	char	*name;

	i = 0;
	j = 0;
	while (arg[i] && arg[i] != '=')
		i++;
	name = ft_malloc(i + 1);
	while (j < i)
	{
		name[j] = arg[j];
		j++;
	}
	name[j] = '\0';
	return (name);
}

char	*ft_strrchr(const char *s, int c)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	while (i >= 0)
	{
		if (s[i] == (char)c)
			return ((char *)(s));
		i--;
	}
	return (NULL);
}

char	*extract_var_value(char *arg)
{
	char	*equal;

	equal = ft_strchr(arg, '='); //ft_str
	if (!equal)
		return (NULL);
	return (ft_strdup(equal + 1));
}
