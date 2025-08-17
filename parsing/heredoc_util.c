/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_util.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 13:45:26 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/15 18:07:14 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	*static_fd(void)
{
	static int	fd;

	return (&fd);
}

void	signal_heredoc(int sig)
{
	(void)sig;
	write(2, "\n", 1);
	close(*static_fd());
	ft_free_all();
	exit(130);
}

char	*random_fct(void)
{
	int		fd;
	char	buffer;
	char	str[9];
	int		i;

	i = 0;
	fd = open("/dev/random", O_RDONLY);
	while (i < 9)
	{
		read(fd, &buffer, 1);
		if (ft_isalnum(buffer))
		{
			str[i++] = buffer;
		}
	}
	str[i] = '\0';
	close(fd);
	return (ft_strjoin("/tmp/", str));
}

void	heredoc_child_process(int fd, char *delimiter)
{
	char	*str;
	
	signal(SIGINT, signal_heredoc);
	while (1)
	{
		str = readline(">");
		if (!str || (ft_strcmp(str, delimiter) == 0))
			break ;
		write(fd, str, ft_strlen(str));
		write(fd, "\n", 1);
	}
	close(fd);
	ft_free_all();
	exit(0);
}

int	single_heredoc(t_redir *red)
{
	char	*filename;
	int		fd, pid, status;
	
	status = 0;
	filename = random_fct();
	if (!filename)
	{
		perror("heredoc: random_fct");
		return (1);
	}
	fd = open(filename, O_CREAT | O_WRONLY, 0664);
	if (fd < 0)
	{
		perror("heredoc: open");
		free(filename);
		return (1);
	}
	*static_fd() = fd;
	signal(SIGINT, SIG_IGN);
	pid = fork();
	if (pid < 0)
	{
		perror("heredoc: fork");
		close(fd);
		free(filename);
		return (1);
	}
	if (pid == 0)
	{
		heredoc_child_process(fd, red->filename);
	}
	wait(&status);
	if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGINT)
			return (130);
	}
	else if (WIFEXITED(status))
	{
		close(fd);
		red->filename = ft_strdup(filename);
		return (WEXITSTATUS(status));
	}
	return (0);
}
// int	single_heredoc(t_redir *red)
// {
// 	char	*str;
// 	char	*filename;

// 	int (fd), (pid), (status);
// 	status = 0;
// 	filename = random_fct();
// 	fd = open(filename, O_CREAT | O_WRONLY, 0664);
// 	*static_fd() = fd;
// 	signal(SIGINT, SIG_IGN);
// 	pid = fork();
// 	if (pid == 0)
// 	{
// 		signal(SIGINT, signal_heredoc);
// 		while (1)
// 		{
// 			str = readline(">");
// 			if (!str || (ft_strcmp(str, red->filename) == 0))
// 				break ;
// 			write(fd, str, ft_strlen(str));
// 			write(fd, "\n", 1);
// 		}
// 		close(fd);
// 		ft_free_all();
// 		exit(0);
// 	}
// 	wait(&status);//just one child
// 	if (WIFSIGNALED(status))//ctrc 130
// 	{
// 		if (WTERMSIG(status) == SIGINT)
// 			return (130);
// 	}
// 	else if (WIFEXITED(status))//normal 0
// 	{
// 		close(fd);
// 		red->filename = ft_strdup(filename);
// 		return (WEXITSTATUS(status));//0
// 	}
// 	return (0);
// }
