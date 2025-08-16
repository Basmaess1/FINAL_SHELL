/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_error.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 06:25:51 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/15 13:54:09 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static int	check_pipe_errors(t_token *token)
{
	if (token->type == TK_PIPE)
	{
		ft_putstr_fd("minishell: syntax error near unexpected token\n", 2);
		return (1);
	}
	return (0);
}

static int	check_consecutive_pipes(t_token *token)
{
	if (token->type == TK_PIPE && token->next && token->next->type == TK_PIPE)
	{
		ft_putstr_fd("minishell: syntax error near unexpected token\n", 2);
		return (1);
	}
	return (0);
}

static int	check_redirection_syntax(t_token *token)
{
	if (is_redirection(token->type))
	{
		if (!token->next || token->next->type != TK_WORD)
		{
			ft_putstr_fd("minishell: syntax error near unexpected token\n", 2);
			return (1);
		}
	}
	return (0);
}

static int	check_pipe_sequence(t_token *token)
{
	if (token->type == TK_PIPE && token->next)
	{
		if (token->next->type != TK_WORD && !is_redirection(token->next->type))
		{
			ft_putstr_fd("minishell: syntax error near unexpected token\n", 2);
			return (1);
		}
	}
	return (0);
}

int	check_syntax(t_token *token)
{
	if (!token)
		return (0);
	if (check_pipe_errors(token))
		return (1);
	while (token)
	{
		if (check_consecutive_pipes(token))
			return (1);
		if (check_redirection_syntax(token))
			return (1);
		if (check_pipe_sequence(token))
			return (1);
		token = token->next;
	}
	return (0);
}
