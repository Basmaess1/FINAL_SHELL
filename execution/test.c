#include "execution.h"

int	pipe_time(t_command *liste, t_env_struct *env_struct)
{
	t_command *current;
	int fd[2];
	int *pid;
	int prev_fd = -1;

	current = liste;
	pid = malloc(pipe_nbr(current) * sizeof(int));
	while(current)
	{
		pipe(fd);
		if (prev_fd == -1)
		{
			pid = fork();
			if (pid == 0)
			{
				dup2(fd[1], STDOUT_FILENO);
				close(fd[1]);
				close(fd[0]);
				prev_fd = fd[1];
				char *path= ft_strjoin("/usr/bin", current->argv[0]);
				execve(path, current->argv, env_struct->envv);
			}
		}
		else
		{
			pipe(fd);
			pid = fork();
			if (pid == 0)
			{
				dup2(fd[1], STDOUT_FILENO);
				dup2(fd[0], STDIN_FILENO);
				close(fd[1]);
				close(fd[0]);
				prev_fd = fd[1];
				char *path= ft_strjoin("/usr/bin", current->argv[0]);
				execve(path, current->argv, env_struct->envv);
			}
		}
		current = current->next;
	}
}