/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rebuild_env.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 11:52:38 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/20 00:28:52 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static int	count_env_nodes(t_env *env)
{
	int	count;

	count = 0;
	while (env)
	{
		count++;
		env = env->next;
	}
	return (count);
}

static char	*create_env_line(t_env *env_node)
{
	int		len;
	char	*line;

	len = ft_strlen(env_node->var) + 1;
	if (env_node->value)
		len += ft_strlen(env_node->value) + 1;
	line = ft_malloc(len * sizeof(int));
	if (!line)
		return (NULL);
	ft_strcpy(line, env_node->var);
	ft_strcat(line, "=");
	if (env_node->value)
		ft_strcat(line, env_node->value);
	return (line);
}

char	**rebuild_envv(t_env *env)
{
	char	**envv;
	char	*line;
	int		i;

	envv = ft_malloc(sizeof(char *) * (count_env_nodes(env) + 1));
	i = 0;
	while (env)
	{
		line = create_env_line(env);
		if (!line)
			return (NULL);
		envv[i++] = line;
		env = env->next;
	}
	envv[i] = NULL;
	return (envv);
}

char	**copy_of_env(char **env)
{
	char	**s;

	int (i), (j);
	i = 0;
	while (env[i])
		i++;
	s = ft_malloc(sizeof(char *) * (i + 1));
	i = 0;
	while (env[i])
	{
		s[i] = ft_strdup(env[i]);
		if (!s[i])
		{
			j = 0;
			while (j < i)
			{
				s[j] = NULL;
				j++;
			}
			s = NULL;
			return (NULL);
		}
		i++;
	}
	return ((s[i] = NULL), s);
}

t_env_struct	*init_env_struct(char **env)
{
	t_env_struct	*env_struct;

	env_struct = ft_malloc(sizeof(t_env_struct));
	env_struct->env = env_to_liste(env);
	env_struct->envv = copy_of_env(env);
	return (env_struct);
}
