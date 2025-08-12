/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenization.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 03:20:42 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/12 20:43:47 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int token_status(int set)
{
	static int status;
	if (set >= 0)
		status = set;
	return (status);
}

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
		// free_tokens(head);
		return (NULL);
	}
	add_token(&last, NULL, TK_END);
	if (!head)
		head = last;
	return (head);
}
