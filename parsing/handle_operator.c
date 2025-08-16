/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_operator.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 09:50:55 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/15 14:03:12 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	handle_operator(const char *input, size_t *i, t_token **last,
		t_token **head)
{
	t_token_type	type;
	size_t			op_len;
	char			*value;

	if (input[*i] == '|' && input[*i + 1] == '|')
	{
		ft_putstr_fd("minishell: syntax error near unexpected token `||'\n", 2);
		token_status(2);
		return ;
	}
	type = get_operator_type(&input[*i]);
	if (type == TK_DGREAT || type == TK_HEREDOC)
		op_len = 2;
	else
		op_len = 1;
	value = ft_strndup(input + *i, op_len);
	add_token(last, value, type);
	if (!*head)
		*head = *last;
	*i += op_len;
}
