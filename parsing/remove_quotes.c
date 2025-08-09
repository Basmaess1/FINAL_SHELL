/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_quotes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 00:56:18 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/10 00:56:41 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

char	*remove_quotes(const char *str)
{
	size_t	len;
	char	*result;

	if (!str)
		return (NULL);
	len = strlen(str);
	// Only remove if both start and end are matching quotes
	if (len >= 2 && ((str[0] == '"' && str[len-1] == '"')
		|| (str[0] == '\'' && str[len-1] == '\'')))
	{
		result = malloc(len - 1);
		if (!result)
			return (NULL);
		memcpy(result, str + 1, len - 2);
		result[len - 2] = '\0';
		return (result);
	}
	else
	{
		// No outer quotes: just duplicate
		result = ft_strdup(str);
		return (result);
	}
}
