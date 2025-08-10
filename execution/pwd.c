#include "execution.h"

void get_path(t_env_struct *env_struct)
{
	int i;
	int j;
	char *path;

	path = getcwd(NULL, 0);
	if (!path)
	{
		i = 0;
		while(env_struct->envv[i])
		{
			if (strncmp(env_struct->envv[i], "PWD=", 4) == 0)
			{
				j = 4;
				while(env_struct->envv[i][j])
				{
					printf("%c",env_struct->envv[i][j]);
					j++;
				}
				printf("\n");
				break ;
			}
			i++;
		}
	}
	else
	{
		printf("%s\n", path);
		free(path);
	}
}
