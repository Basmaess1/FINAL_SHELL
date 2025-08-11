/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 02:44:20 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/11 22:18:45 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static char	*ft_strcpy1(char *dest, const char *src)
{
	while (*src)
	{
		*dest++ = *src++;
	}
	return (dest);
}

static char	*ft_strcat1(char *dest, const char *src)
{
	while (*src)
	{
		*dest++ = *src++;
	}
	*dest = '\0';
	return (dest);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	i;
	size_t	j;
	char	*res;

	if (!s1 || !s2)
		return (NULL);
	i = ft_strlen(s1);
	j = ft_strlen(s2);
	res = (char *)ft_malloc(sizeof(char) * (i + j + 1));
	if (!res)
		return (NULL);
	ft_strcpy1(res, s1);
	ft_strcat1(res + i, s2);
	return (res);
}
