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

// static void	handle_unclosed_quote_error(char quote)
// {
// 	if (quote == '\'')
// 		ft_putstr_fd("minishell: syntax error: unclosed single_quote\n", 2);
// 	else
// 		ft_putstr_fd("minishell: syntax error: unclosed double_quote\n", 2);
// 	token_status(2);
// }

// static int	get_quote_type(char quote)
// {
// 	if (quote == '\'')
// 		return (1);
// 	else if (quote == '"')
// 		return (2);
// 	return (0);
// }

// static int	validate_quoted_string(const char *input, size_t i,
// 		size_t len, char quote)
// {
// 	if (input[i + len] != quote)
// 	{
// 		handle_unclosed_quote_error(quote);
// 		return (0);
// 	}
// 	return (1);
// }

// static t_token	*create_quoted_token(const char *input, size_t i, size_t len,
// 		char quote, t_token **last)
// {
// 	char	*value;
// 	t_token	*new;

// 	value = ft_strndup(input + i, len);
// 	if (!value)
// 		return (NULL);
// 	new = add_token(last, value, TK_WORD);
// 	if (new)
// 		new->quote_type = get_quote_type(quote);
// 	return (new);
// }

// void	handle_quoted(const char *input, size_t *i, t_token **last, t_token **head)
// {
// 	char	quote;
// 	size_t	len;
// 	t_token	*new;

// 	quote = input[(*i)++];
// 	len = get_quote_len(input, *i, quote);
// 	if (!validate_quoted_string(input, *i, len, quote))
// 		return ;
// 	new = create_quoted_token(input, *i, len, quote, last);
// 	if (!new)
// 		return ;
// 	if (!*head)
// 		*head = *last;
// 	*i += len;
// 	if (input[*i])
// 		(*i)++;
// }

void handle_quoted(const char *input, size_t *i, t_token **last, t_token **head)
{
	char quote;
	char *value;
	size_t len;
	int quote_type;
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
