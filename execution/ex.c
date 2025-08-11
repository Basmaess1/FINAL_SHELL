#include "execution.h"
// ft_strcmp
// ft_strcpy

int	fct(t_command *liste, t_env_struct *env_struct)
{
	int status;

	status = 0;
	if (liste->next != NULL)
	{
		status = pipe_time(liste, env_struct);
	}
	else
	{
		if (has_redirections(liste))
		{
		   status = execute_single_with_redirections(liste, env_struct);
		}
		else
		{
			if (is_builtin(liste->argv[0]))
				status = execute_builtin(liste, env_struct);
			else
			{
				if(liste->argv[0][0] == '/')
				{
					printf("%s: No such file or directory\n", liste->argv[0]);
					return (126);
				}
				ft_execute_command(liste, env_struct);
			}
		}
			return(status);
	}
	return(status);
}
