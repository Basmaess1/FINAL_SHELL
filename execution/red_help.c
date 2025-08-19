/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   red_help.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 01:08:45 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/19 10:52:17 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

t_redir	*create_redirection(t_token_type type, char *file)
{
	t_redir	*redir;

	redir = ft_malloc(sizeof(t_redir));
	redir->type = type;
	redir->filename = ft_strdup(file);
	if (!redir->filename)
	{
		redir = NULL;
		return (NULL);
	}
	redir->next = NULL;
	return (redir);
}

int	has_redirections(t_command *cmd)
{
	return (cmd && (cmd->in_redir != NULL || cmd->out_redir != NULL));
}

int	inthandle_input_redirection(t_command *cmd)
{
	t_redir	*redir;
	int		fd;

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
				return (perror(redir->filename), -1);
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
	return (0);
}
