/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 00:36:54 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/11 23:18:00 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

size_t	get_word_len(const char *input, size_t i)
{
	size_t	len;
	char	quote;

	len = 0;
	while (input[i + len] && !ft_isspace(input[i + len])
		&& !is_operator(&input[i + len]))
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

size_t	get_quote_len(const char *input, size_t i, char quote)
{
	size_t	len;

	len = 0;
	while (input[i + len] && input[i + len] != quote)
		len++;
	return (len);
}

static size_t	process_quotes(const char *input, size_t *i, size_t end,
					char *result)
{
	char	quote;
	size_t	result_pos;

	result_pos = 0;
	quote = input[*i];
	(*i)++;
	while (*i < end && input[*i] != quote)
	{
		result[result_pos++] = input[*i];
		(*i)++;
	}
	if (*i < end && input[*i] == quote)
		(*i)++;
	return (result_pos);
}

char	*process_mixed_word(const char *input, size_t start, size_t len)
{
	char	*result;
	size_t	i;
	size_t	end;
	size_t	chars_added;
	size_t	result_pos;
	
	result = ft_malloc(len + 1);
	// if (!result)
	// 	return (NULL);
	result_pos = 0;
	i = start;
	end = start + len;
	while (i < end)
	{
		if (input[i] == '"' || input[i] == '\'')
		{
			chars_added = process_quotes(input, &i, end, &result[result_pos]);
			result_pos += chars_added;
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
