# include <stdio.h>
# include <limits.h>
# include <unistd.h>
# include <stdlib.h>
# include <sys/wait.h>
# include <fcntl.h>

int main(int ac, char **av, char **env)
{
	char *arg2[]={"cat", NULL};
	char *arg1[] ={"ls", NULL};
	int fd[2];
	pipe(fd);
	int pid = fork();
	if (pid == 0)
	{
		dup2(fd[1], STDOUT_FILENO);
		close(fd[1]);
		close(fd[0]);
		execve("/usr/bin/ls", arg2, env);
	}
	int pid2 = fork();
	if(pid2 == 0)
	{
		dup2(fd[0], STDIN_FILENO);
		close(fd[1]);
		close(fd[0]);
		execve("/usr/bin/cat", arg1, env);
	}
	close(fd[1]);
	close(fd[0]);
	wait(NULL);
	wait(NULL);
}