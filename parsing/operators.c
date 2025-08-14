/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operators.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 00:34:55 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/10 11:43:57 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	ft_isspace(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f'
		|| c == '\r');
}

int	is_operator(const char *s)
{
	return (*s == '|' || *s == '<' || *s == '>');
}

t_token_type	get_operator_type(const char *s)
{
	if (s[0] == '|' && s[1] == '|')
		return (-1);
	if (s[0] == '>' && s[1] == '>')
		return (TK_DGREAT);
	if (s[0] == '<' && s[1] == '<')
		return (TK_HEREDOC);
	if (s[0] == '>')
		return (TK_GREAT);
	if (s[0] == '<')
		return (TK_LESS);
	if (s[0] == '|')
		return (TK_PIPE);
	return (TK_END);
}

int	is_redirection(t_token_type type)
{
	return (type == TK_GREAT || type == TK_LESS
		|| type == TK_DGREAT || type == TK_HEREDOC);
}

int	ft_isalnum(int c)
{
	if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= 48
			&& c <= 57))
		return (1);
	return (0);
}
