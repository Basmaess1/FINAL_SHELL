#include "execution.h"

t_redir *create_redirection(t_token_type type, char *file)
{
	t_redir *redir;

	redir = malloc(sizeof(t_redir));
	if (!redir)
		return NULL;
	redir->type = type;
	redir->filename = strdup(file);
	if (!redir->filename)
	{
		free(redir);
		return NULL;
	}
	redir->next = NULL;
	return redir;
}

void add_input_redirection(t_command *cmd, t_redir *redir)
{
	if (!cmd || !redir)
		return;
	
	if (!cmd->in_redir)
	{
		cmd->in_redir = redir;
	}
	else
	{
		t_redir *current = cmd->in_redir;
		while (current->next)
			current = current->next;
		current->next = redir;
	}
}

void add_output_redirection(t_command *cmd, t_redir *redir)
{
	if (!cmd || !redir)
		return;
	if (!cmd->out_redir)
	{
		cmd->out_redir = redir;
	}
	else
	{
		t_redir *current = cmd->out_redir;
		while (current->next)
			current = current->next;
		current->next = redir;
	}
}

void free_redirections(t_redir *redir)
{
	t_redir *current = redir;
	t_redir *next;
	
	while (current)
	{
		next = current->next;
		free(current->filename);
		free(current);
		current = next;
	}
}

int has_redirections(t_command *cmd)
{
	return (cmd && (cmd->in_redir != NULL || cmd->out_redir != NULL));
}

int handle_input_redirection(t_command *cmd)
{
	t_redir *redir;
	int fd;

	fd = -1;
	redir = cmd->in_redir;
	while (redir)
	{
		if (redir->type == TK_LESS || redir->type == TK_HEREDOC)
		{
			if (fd != -1)
				close(fd);
			fd = open(redir->filename, O_RDONLY);
			if (fd == -1)
			{
				perror(redir->filename);
				return -1;
			}
			if (redir->type == TK_HEREDOC)
				unlink(redir->filename);
		}
		redir = redir->next;
	}
	if (fd != -1)
	{
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
	return 0;
}

static int	open_redirect_file(t_redir *redir)
{
	int	fd;
	int	flags;

	flags = O_WRONLY | O_CREAT;
	if (redir->type == TK_GREAT)
		flags |= O_TRUNC;
	else if (redir->type == TK_DGREAT)
		flags |= O_APPEND;
	else
		return (-1);
	fd = open(redir->filename, flags, 0644);
	if (fd == -1)
	{
		perror(redir->filename);
	}
	return (fd);
}

int	handle_output_redirection(t_command *cmd)
{
	t_redir	*redir;
	int		fd;
	int		new_fd;

	redir = cmd->out_redir;
	fd = -1;
	while (redir)
	{
		new_fd = open_redirect_file(redir);
		if (new_fd == -1)
			return (-1);
		if (fd != -1)
			close(fd);
		fd = new_fd;
		redir = redir->next;
	}
	if (fd != -1)
	{
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
	return (0);
}



void close_files(int *fd)
{
	dup2(fd[0], STDOUT_FILENO);
	dup2(fd[1], STDIN_FILENO);
	close(fd[0]);
	close(fd[1]);
}
int execute_single_with_redirections(t_command *cmd, t_env_struct *env_struct)
{
	int fd[2];
	int exit_status= 0;

	fd[0] = dup(STDOUT_FILENO);
	fd[1] = dup(STDIN_FILENO);
	if (handle_input_redirection(cmd) == -1)
	{
		close_files(fd);
		return (1);
	}
	if (handle_output_redirection(cmd) == -1)
	{
		close_files(fd);
		return (1);
	}
	if (!cmd->argv || !cmd->argv[0])
		;
	else if (is_builtin(cmd->argv[0]))
	{
		exit_status= execute_builtin(cmd, env_struct);
	}
	else
	{
		exit_status = ft_execute_command(cmd, env_struct);

	}
	close_files(fd);
	return (exit_status);
}


// int execute_single_with_redirections(t_command *cmd, t_env_struct *env_struct)
// {
// 	int fd[2];
// 	int exit_status = 0;

// 	fd[0] = dup(STDOUT_FILENO);
// 	fd[1] = dup(STDIN_FILENO);
	
// 	if (handle_input_redirection(cmd) == -1)
// 	{
// 		dup2(fd[0], STDOUT_FILENO);
// 		dup2(fd[1], STDIN_FILENO);
// 		close(fd[0]);
// 		close(fd[1]);
// 		return (1);
// 	}
	
// 	if (handle_output_redirection(cmd) == -1)
// 	{
// 		dup2(fd[0], STDOUT_FILENO);
// 		dup2(fd[1], STDIN_FILENO);
// 		close(fd[0]);
// 		close(fd[1]);
// 		return (1);
// 	}
	
// 	if (!cmd->argv || !cmd->argv[0])
// 	{
// 		// Empty command, do nothing
// 	}
// 	else if (is_builtin(cmd->argv[0]))
// 	{
// 		exit_status = execute_builtin(cmd, env_struct);
// 	}
// 	else
// 	{
// 		exit_status = ft_execute_command(cmd, env_struct);
// 	}
	
// 	dup2(fd[0], STDOUT_FILENO);
// 	dup2(fd[1], STDIN_FILENO);
// 	close(fd[0]);
// 	close(fd[1]);
	
// 	return (exit_status);
// }