/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_word.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 13:45:10 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/15 14:37:47 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static void	print_quote_error(char quote)
{
	if (quote == '\'')
		ft_putstr_fd("minishell: syntax error: unclosed single_quote\n", 2);
	else
		ft_putstr_fd("minishell: syntax error: unclosed double_quote\n", 2);
	token_status(2);
}

static int	validate_quotes(const char *input, size_t start,
		size_t len, int *has_quotes)
{
	size_t	j;
	char	quote;

	j = start;
	*has_quotes = 0;
	while (j < start + len)
	{
		if (input[j] == '"' || input[j] == '\'')
		{
			*has_quotes = 1;
			quote = input[j++];
			while (j < start + len && input[j] != quote)
				j++;
			if (j >= start + len || input[j] != quote)
			{
				print_quote_error(quote);
				return (0);
			}
			j++;
		}
		else
			j++;
	}
	return (1);
}

void	handle_word(const char *input, size_t *i, t_token **last,
		t_token **head)
{
	size_t	len;
	char	*value;
	size_t	start;
	int		has_quotes;

	start = *i;
	len = get_word_len(input, *i);
	if (!validate_quotes(input, start, len, &has_quotes))
		return ;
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
// void handle_word(const char *input, size_t *i, t_token **last, t_token **head)
// {
// 	size_t len;
// 	char *value;
// 	size_t start;
// 	int has_quotes;
// 	char	quote;

// 	start = *i;
// 	has_quotes = 0;
// 	len = get_word_len(input, *i);
// 	size_t j = start;
// 	while (j < start + len)
// 	{
// 		if (input[j] == '"' || input[j] == '\'')
// 		{
// 			has_quotes = 1;
// 			quote = input[j];
// 			j++;
// 			while (j < start + len && input[j] != quote)
// 				j++;
// 			if (j >= start + len || input[j] != quote)
// 			{
// 				if (quote == '\'')
//                     ft_putstr_fd("minishell: syntax error: unclosed single_quote\n", 2);
// 				else
//                     ft_putstr_fd("minishell: syntax error: unclosed double_quote\n", 2);
// 				token_status(2);
// 				return;
// 			}
// 			j++;
// 		}
// 		else
// 			j++;
// 	}
// 	if (has_quotes)
// 		value = process_mixed_word(input, start, len);
// 	else
// 		value = ft_strndup(input + *i, len);
// 	if (!value)
// 		return ;
// 	add_token(last, value, TK_WORD);
// 	if (!*head)
// 		*head = *last;
// 	*i += len;
// }
