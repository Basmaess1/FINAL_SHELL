/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_quotes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 13:44:58 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/15 14:35:37 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static char	*process_quote_validation(const char *input, size_t *i, char *quote)
{
	char	*value;
	size_t	len;

	*quote = input[(*i)++];
	len = get_quote_len(input, *i, *quote);
	if (input[*i + len] != *quote)
	{
		if (*quote == '\'')
			ft_putstr_fd("minishell: syntax error: unclosed single_quote\n", 2);
		else
			ft_putstr_fd("minishell: syntax error: unclosed double_quote\n", 2);
		token_status(2);
		return (NULL);
	}
	value = ft_strndup(input + *i, len);
	if (!value)
		return (NULL);
	*i += len;
	if (input[*i])
		(*i)++;
	return (value);
}

static void	create_quoted_token(char *value, char quote, t_token **last,
		t_token **head)
{
	int		quote_type;
	t_token	*new;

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
}

void	handle_quoted(const char *input, size_t *i, t_token **last,
		t_token **head)
{
	char	quote;
	char	*value;

	value = process_quote_validation(input, i, &quote);
	if (!value)
		return ;
	create_quoted_token(value, quote, last, head);
}

// void handle_quoted(const char *input, size_t *i, t_token **last, t_token **head)
// {
// 	char quote;
// 	char *value;
// 	size_t len;
// 	int quote_type;
// 	t_token *new;

// 	quote = input[(*i)++];
// 	len = get_quote_len(input, *i, quote);
// 	if (input[*i + len] != quote)
// 	{
// 		if (quote == '\'')
//             ft_putstr_fd("minishell: syntax error: unclosed single_quote\n", 2);
// 		else
//             ft_putstr_fd("minishell: syntax error: unclosed double_quote\n", 2);
// 		token_status(2);
// 		return ;
// 	}
// 	value = ft_strndup(input + *i, len);
// 	if (!value)
// 		return ;
// 	quote_type = 0;
// 	if (quote == '\'')
// 		quote_type = 1;
// 	else if (quote == '"')
// 		quote_type = 2;
// 	new = add_token(last, value, TK_WORD);
// 	if (new)
// 		new->quote_type = quote_type;
// 	if (!*head)
// 		*head = *last;
// 	*i += len;
// 	if (input[*i])
// 		(*i)++;
// }
