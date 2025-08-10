/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 09:50:55 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/10 10:04:14 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void handle_quoted(const char *input, size_t *i, t_token **last, t_token **head)
{
	char quote;
	char *value;
	size_t len;
	int quote_type;
	char *quote_name;
	t_token *new;

	quote = input[(*i)++];
	len = get_quote_len(input, *i, quote);
	if (input[*i + len] != quote)
	{
		if (quote == '\'')
            ft_putstr_fd("minishell: syntax error: unclosed single_quote\n", 2);
		else
            ft_putstr_fd("minishell: syntax error: unclosed double_quote\n", 2);
		token_status(2);
		return ;
	}
	value = ft_strndup(input + *i, len);
	if (!value)
		return ;
	quote_type = 0;
	if (quote == '\'')
		quote_type = 1;
	else if (quote == '"')
		quote_type = 2;
	new = add_token(last, value, TK_WORD);
	if (new)
		new->quote_type = quote_type;
	if (!*head)
		*head = *last;
	*i += len;
	if (input[*i])
		(*i)++;
}

void handle_operator(const char *input, size_t *i, t_token **last, t_token **head)
{
	t_token_type type;
	size_t op_len;
	char *value;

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

void handle_word(const char *input, size_t *i, t_token **last, t_token **head)
{
	size_t len;
	char *value;
	size_t start = *i;
	char *quote_name;
	int has_quotes = 0;

	len = get_word_len(input, *i);
	size_t j = start;
	while (j < start + len)
	{
		if (input[j] == '"' || input[j] == '\'')
		{
			has_quotes = 1;
			char quote = input[j];
			j++;
			while (j < start + len && input[j] != quote)
				j++;
			
			if (j >= start + len || input[j] != quote)
			{
				if (quote == '\'')
                {
                    ft_putstr_fd("minishell: syntax error: unclosed single_quote\n", 2);
                }
				else
                {
                    ft_putstr_fd("minishell: syntax error: unclosed double_quote\n", 2);
                }
				token_status(2);
				return;
			}
			j++;
		}
		else
			j++;
	}
	if (has_quotes)
		value = process_mixed_word(input, start, len);
	else
		value = ft_strndup(input + *i, len);
	
	if (!value)
		return ;
	add_token(last, value, TK_WORD);
	if (!*head)
		*head = *last;
	*i += len;
}
