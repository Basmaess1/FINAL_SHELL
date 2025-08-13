#include "execution.h"

static void	print_pwd_from_env(t_env_struct *env_struct)
{
	int	i;

	i = 0;
	while (env_struct->envv[i])
	{
		if (ft_strncmp(env_struct->envv[i], "PWD=", 4) == 0)
		{
			printf("%s\n", env_struct->envv[i] + 4);
			return ;
		}
		i++;
	}
}

void	get_path(t_env_struct *env_struct)
{
	char	*path;

	path = getcwd(NULL, 0);
	if (path)
	{
		printf("%s\n", path);
		free(path);
	}
	else
		print_pwd_from_env(env_struct);
}
