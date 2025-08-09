/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_error.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 06:25:51 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/10 00:54:28 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int check_syntax(t_token *token)
{
	const char *val;

	if (!token)
		return (0);
	if (token->type == TK_PIPE) 
	{
		ft_putstr_fd("minishell: syntax error near unexpected token `|`\n", 2);
		return (1);
	}
	while (token && token->type != TK_END) 
	{
		if (token->type == TK_PIPE && token->next && token->next->type == TK_PIPE) 
		{
			ft_putstr_fd("minishell: syntax error near unexpected token `|`\n", 2);
			return (1);
		}
		if (is_redirection(token->type)) 
		{
			if (!token->next || token->next->type == TK_END || token->next->type != TK_WORD) 
			{
				if (token->next && token->next->value)
					val = token->next->value;
				else
					val = "newline";
				fprintf(stderr, "minishell: syntax error near unexpected token `%s`\n", val);
				return (1);
			}
		}
		if (token->type == TK_PIPE) 
		{
			if (!token->next || token->next->type == TK_END) 
			{
				ft_putstr_fd("minishell: syntax error near unexpected token `|`\n", 2);
				return (1);
			}
			if (token->next->type != TK_WORD)
			{
				if (token->next->value)
					val = token->next->value;
				else
					val = "newline";
				fprintf(stderr, "minishell: syntax error near unexpected token `%s`\n", val);
				return (1);
			}
		}
		
		token = token->next;
	}
	return (0);
}
