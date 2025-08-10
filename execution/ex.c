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
				pid_t pid = fork();
				if (pid == 0)
				{
					ft_execute_command(liste, env_struct);
				}
				else if (pid > 0)
				{
					signal(SIGINT, SIG_IGN);
					wait(&status);
					// signal(SIGINT, sig_handler);
					if (WIFEXITED(status))
					{
						return (WEXITSTATUS(status));
					}
					else if (WIFSIGNALED(status))
					{
						if (WTERMSIG(status) == SIGINT)
						{
							write(2, "\n", 1);
							
						}
						else if (WTERMSIG(status) == SIGQUIT)
						{
							write(2, "Quit\n", 5);
						}
						return (128 + WTERMSIG(status));
					}
					else
						return (1);
				}
				else
					perror("fork");
			}
		}
	}
	return(status);
}
