/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 03:20:13 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/13 16:33:43 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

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
				if (single_heredoc(red) == 130)
					return (0);
			}
			red = red->next;
		}
		tmp = tmp->next;
	}
	return (1);
}
