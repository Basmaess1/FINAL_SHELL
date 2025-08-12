#include "execution.h"

// int pipe_time(t_command *liste, t_env_struct *env_struct)
// {
// 	t_command *current;
// 	int prev_fd;
// 	int fd[2];
// 	pid_t pid;
// 	int status;

// 	current = liste;
// 	prev_fd = -1;
// 	status = 0;
// 	while (current)
// 	{
// 		if (current->next)
// 		{
// 			if (pipe(fd) == -1)
// 			{
// 				perror("pipe");
// 				return (1);
// 			}
// 		}
// 		pid = fork();
// 		if (pid == -1)
// 		{
// 			perror("fork");
// 			return (1);
// 		}
// 		signal(SIGINT, SIG_DFL);
// 		signal(SIGQUIT, SIG_DFL);
// 		if (pid == 0)
// 		{
// 			if (prev_fd != -1)
// 			{
// 				dup2(prev_fd, STDIN_FILENO);
// 				close(prev_fd);
// 			}
// 			if (current->next)
// 			{
// 				close(fd[0]);
// 				dup2(fd[1], STDOUT_FILENO);
// 				close(fd[1]);
// 			}
// 			if (current->in_redir)
// 			{
// 				if (handle_input_redirection(current) == -1)
// 					return (1);
// 			}
// 			if (current->out_redir)
// 			{
// 				if (handle_output_redirection(current) == -1)
// 					return (1);
// 			}
// 			if (is_builtin(current->argv[0]))
// 			{
// 				execute_builtin(current, env_struct);
// 				return (0);
// 			}
// 			else
// 				ft_execute_command(current, env_struct);
// 		}
// 		else
// 		{
// 			if (prev_fd != -1)
// 				close(prev_fd);
// 			if (current->next)
// 			{
// 				close(fd[1]);
// 				prev_fd = fd[0];
// 			}
// 		}
// 		current = current->next;
// 	}
// 	if (prev_fd != -1)
// 		close(prev_fd);
// 	signal(SIGINT, SIG_IGN);
// 	while (wait(&status) > 0);
// 	signal(SIGINT, sig_handler);
// 	if (WIFSIGNALED(status))
// 	{
// 		if (WTERMSIG(status) == SIGINT)
// 		{
// 			write(2, "\n", 1);
// 		}
// 		else if (WTERMSIG(status) == SIGQUIT)
// 		{
// 			write(2, "Quit\n", 5);
// 		}
// 	}
// 	return(0);
// }


#include "execution.h"

int pipe_time(t_command *liste, t_env_struct *env_struct)
{
	t_command *current;
	int prev_fd;
	int fd[2];
	pid_t pid;
	int status;
	int last_status = 0;

	current = liste;
	prev_fd = -1;
	status = 0;
	while (current)
	{
		if (current->next)
		{
			if (pipe(fd) == -1)
			{
				perror("pipe");
				return (1);
			}
		}
		signal(SIGINT, SIG_IGN);
		pid = fork();
		if (pid == -1)
		{
			perror("fork");
			if (prev_fd != -1)
				close(prev_fd);
			if (current->next)
			{
				close(fd[0]);
				close(fd[1]);
			}
			return (1);
		}
		if (pid == 0)
		{
			signal(SIGINT, SIG_DFL);
			signal(SIGQUIT, SIG_DFL);
			if (prev_fd != -1)
			{
				if (dup2(prev_fd, STDIN_FILENO) == -1)
				{
					perror("dup2 input");
					ft_free_all();
					exit(1);
				}
				close(prev_fd);
			}
			if (current->next)
			{
				close(fd[0]);
				if (dup2(fd[1], STDOUT_FILENO) == -1)
				{
					perror("dup2 output");
					ft_free_all();
					exit(1);
				}
				close(fd[1]);
			}
			if (current->in_redir)
			{
				if (handle_input_redirection(current) == -1)
				{
					ft_free_all();
					exit(1);
				}
			}
			if (current->out_redir)
			{
				if (handle_output_redirection(current) == -1)
				{
					ft_free_all();
					exit(1);
				}
			}
			if (!current->argv)
			{
				ft_free_all();
				exit(0);
			}
			if (is_builtin(current->argv[0]))
			{
				int builtin_status = execute_builtin(current, env_struct);
				ft_free_all();
				exit(builtin_status);
			}
			else
			{
				char *cmd_path = get_pathh(current, env_struct->envv, 0);
				if (!cmd_path)
				{
					write(2, current->argv[0], ft_strlen(current->argv[0]));
					write(2, ": command not found\n", 20);
					ft_free_all();
					exit(127);
				}
				if (execve(cmd_path, current->argv, env_struct->envv) == -1)
				{
					perror("execve");
					// free(cmd_path);
					cmd_path = NULL;
					ft_free_all();
					if (errno == EACCES)
						exit(126);
					else
						exit(127);
				}
				cmd_path = NULL;
				ft_free_all();
				exit(127);
			}
		}
		else
		{
			if (prev_fd != -1)
				close(prev_fd);
			if (current->next)
			{
				close(fd[1]);
				prev_fd = fd[0];
			}
		}
		current = current->next;
	}
	if (prev_fd != -1)
		close(prev_fd);
	while (wait(&status) > 0)
	{
		last_status = status;
	}
	if (WIFEXITED(last_status))
	{
		return (WEXITSTATUS(last_status));
	}
	else if (WIFSIGNALED(last_status))
	{
		int sig = WTERMSIG(last_status);
		if (sig == SIGINT)
		{
			write(2, "\n", 1);
		}
		else if (sig == SIGQUIT)
		{
			write(2, "Quit (core dumped)\n", 19);
		}
		return (128 + sig);
	}
	return (0);
}
