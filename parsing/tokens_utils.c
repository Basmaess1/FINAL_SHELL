/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 00:36:54 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/10 09:50:15 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

size_t get_word_len(const char *input, size_t i)
{
	size_t len;
	char quote;

	len = 0;
	while (input[i + len] && !ft_isspace(input[i + len]) && 
		   !is_operator(&input[i + len]))
	{
		if (input[i + len] == '"' || input[i + len] == '\'')
		{
			quote = input[i + len];
			len++;
			while (input[i + len] && input[i + len] != quote)
				len++;
			if (input[i + len] == quote)
				len++;
		}
		else
		{
			len++;
		}
	}
	return (len);
}

size_t get_quote_len(const char *input, size_t i, char quote)
{
	size_t len;

	len = 0;
	while (input[i + len] && input[i + len] != quote)
		len++;
	return (len);
}

char *process_mixed_word(const char *input, size_t start, size_t len)
{
	char *result = malloc(len + 1);
	if (!result)
		return (NULL);
	
	size_t result_pos = 0;
	size_t i = start;
	size_t end = start + len;
	
	while (i < end)
	{
		if (input[i] == '"' || input[i] == '\'')
		{
			char quote = input[i];
			i++;
			while (i < end && input[i] != quote)
			{
				result[result_pos++] = input[i];
				i++;
			}
			if (i < end && input[i] == quote)
				i++;
		}
		else
		{
			result[result_pos++] = input[i];
			i++;
		}
	} 
	result[result_pos] = '\0';
	return (result);
}
