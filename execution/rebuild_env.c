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

	len = ft_strlen(env_node->var) + 2;
	if (env_node->value)
		len += ft_strlen(env_node->value);
	line = ft_malloc(len);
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
	if (!envv)
		return (NULL);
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
