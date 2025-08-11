#include "execution.h"

char **rebuild_envv(t_env *env)
{
	int count = 0;
	t_env *tmp = env;
	while (tmp)
	{
		count++;
		tmp = tmp->next;
	}
	char **envv = malloc(sizeof(char *) * (count + 1));
	if (!envv)
		return NULL;
	int i = 0;
	tmp = env;
	while (tmp)
	{
		int len = strlen(tmp->var) + strlen(tmp->value) + 2;
		char *line = malloc(len);
		if (!line)
		{
			int j=0;
			while(j < i)
			{
				free(envv[j]);
				j++;
			}
			free(envv);
			return NULL;
		}
		strcpy(line, tmp->var);
		strcat(line, "=");
		if (tmp->value)
			strcat(line, tmp->value);
		envv[i++] = line;
		tmp = tmp->next;
	}
	envv[i] = NULL;
	return envv;
}
