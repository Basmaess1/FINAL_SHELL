/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 03:20:13 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/11 23:59:16 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	ft_isalnum(int c)
{
	if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= 48
			&& c <= 57))
		return (1);
	return (0);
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

int	single_heredoc(t_redir *red)
{
	char	*str;
	char	*filename;
	int 	status;

	int (fd), (pid);
	filename = random_fct();
	fd = open(filename, O_CREAT | O_WRONLY, 0664);
	pid = fork();
	signal(SIGINT, SIG_IGN);
	if (pid == 0)
	{
		signal(SIGINT, SIG_DFL); // saybi handler d heredoc dyalk 
		// kat exiti b 130 w kat ft_free_all() f wst mno
		while (1)
		{
			str = readline("heredoc<<  ");
			if (!str || (ft_strcmp(str, red->filename) == 0))
				break ;
			write(fd, str, ft_strlen(str));
			write(fd, "\n", 1);
		}
		close(fd);
		// free
		ft_free_all();
		exit(0);//success
	}
	wait(&status);
	signal(SIGINT, sig_handler);
	if (WIFSIGNALED(status))
    {
        if (WTERMSIG(status) == SIGINT)
        {
            write(2, "\n", 1);
			return (130);
        }
    }
	close(fd);
	red->filename = ft_strdup(filename);
	return (0);
}

int	handle_heredoc(t_command *cmd)
{
	t_command	*tmp;
	t_redir		*red;

	tmp = cmd;
	while (tmp)
	{
		red = tmp->in_redir;
		while (red)
		{
			if (red->type == TK_HEREDOC)
			{
				if (single_heredoc(red) != 0)
				{
					return (0);//error
				}
			}
			red = red->next;
		}
		tmp = tmp->next;
	}
	return (1);
}
