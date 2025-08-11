/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 09:38:09 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/11 23:15:51 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

void	ft_export(t_command *liste, t_env_struct *env_struct)
{
	t_env *tmp;

	if (liste->args_nbr > 1)
		ft_export1(liste, env_struct);
	else
	{
		tmp = env_struct->env;
    	while(tmp)
    	{
			if(tmp->value)
        		printf("declare -x %s=\"%s\"\n", tmp->var, tmp->value);
			else
				printf("declare -x %s\n", tmp->var);
        	tmp = tmp->next;
    	}
	}
}

char *extract_var_name(char *arg)
{
	int i = 0;
	int j = 0;
	while (arg[i] && arg[i] != '=')
		i++;
	char *name = ft_malloc(i + 1);
	// if (!name)
	// 	return NULL;
	// printf("size = %d\narg = %s\n")
	while(j < i)
	{
		name[j] = arg[j];
		j++;
	}
	name[j] = '\0';
	return name;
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

char *extract_var_value(char *arg)
{
	char *equal = strchr(arg, '=');
	if (!equal)
		return NULL;
	return (strdup(equal + 1));
}
