/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenization.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 03:20:42 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/15 14:26:06 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	token_status(int set)
{
	static int	status;

	if (set >= 0)
		status = set;
	return (status);
}

// static size_t	skip_whitespace_and_check_end(const char *input, size_t i)
// {
// 	while (ft_isspace(input[i]))
// 		i++;
// 	return (i);
// }

// static int	should_treat_quote_as_word(const char *input, size_t i)
// {
// 	size_t	temp_i;
// 	char	quote;

// 	temp_i = i + 1;
// 	quote = input[i];
// 	while (input[temp_i] && input[temp_i] != quote)
// 		temp_i++;
// 	if (input[temp_i] == quote)
// 		temp_i++;
// 	if (input[temp_i] && !ft_isspace(input[temp_i])
// 		&& !is_operator(&input[temp_i]))
// 		return (1);
// 	return (0);
// }

// static void	process_current_token(const char *input, size_t *i, t_token **last,
// 		t_token **head)
// {
// 	if ((input[*i] == '\'' || input[*i] == '"'))
// 	{
// 		if (should_treat_quote_as_word(input, *i))
// 			handle_word(input, i, last, head);
// 		else
// 			handle_quoted(input, i, last, head);
// 	}
// 	else if (is_operator(&input[*i]))
// 		handle_operator(input, i, last, head);
// 	else
// 		handle_word(input, i, last, head);
// }

// t_token	*tokenize(const char *input)
// {
// 	size_t		i;
// 	t_token		*head;
// 	t_token		*last;

// 	i = 0;
// 	head = NULL;
// 	last = NULL;
// 	token_status(0);
// 	while (input[i])
// 	{
// 		i = skip_whitespace_and_check_end(input, i);
// 		if (!input[i])
// 			break ;
// 		process_current_token(input, &i, &last, &head);
// 		if (token_status(-1) == 2)
// 			break ;
// 	}
// 	if (token_status(-1) == 2)
// 		return (NULL);
// 	add_token(&last, NULL, TK_END);
// 	if (!head)
// 		head = last;
// 	return (head);
// }

t_token *tokenize(const char *input)
{
	size_t i;
	t_token *head;
	t_token *last;

	i = 0;
	head = NULL;
	last = NULL;
	token_status(0);
	while (input[i])
	{
		while (ft_isspace(input[i]))
			i++;
		if (!input[i])
			break;
		if ((input[i] == '\'' || input[i] == '"'))
		{
			size_t temp_i = i + 1;
			char quote = input[i];
			while (input[temp_i] && input[temp_i] != quote)
				temp_i++;
			if (input[temp_i] == quote)
				temp_i++;
			if (input[temp_i] && !ft_isspace(input[temp_i]) && !is_operator(&input[temp_i]))
				handle_word(input, &i, &last, &head);
			else
				handle_quoted(input, &i, &last, &head);
		}
		else if (is_operator(&input[i]))
			handle_operator(input, &i, &last, &head);
		else
			handle_word(input, &i, &last, &head);
			
		if (token_status(-1) == 2)
			break;
	}
	if (token_status(-1) == 2)
	{
		return (NULL);
	}
	add_token(&last, NULL, TK_END);
	if (!head)
		head = last;
	return (head);
}
