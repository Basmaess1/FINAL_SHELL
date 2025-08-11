/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 02:39:18 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/11 23:21:28 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int ft_strlen1(const char *s, int flag)
{
	int j;
	int size;

	j = 0;
	size = 0;
	while(s[j] && s[j] != '=')
		j++;
	if (flag == 1)
	{
		if (s[j] == '=')
			j++;
		while(s[j])
		{
			size++;
			j++;
		}
	}
	else
		size = j;
	return (size);
}

char *ft_strdup1(const char *s, int flag)
{
	char *str;
	int i;
	int start;

	i = 0;
	start = 0;
	str = (char *)ft_malloc(sizeof(char) * (ft_strlen1(s, flag) + 1));
	// if (!str)
	// 	return (NULL);
	if (flag == 0)
	{
		while (s[i] && s[i] != '=')
		{
			str[i] = s[i];
			i++;
		}
	}
	else
	{
		while(s[start] && s[start] != '=')
			start++;
		if (s[start] == '=')
			start++;
		while (s[start])
		{
			str[i] = s[start];
			i++;
			start++;
		}
	}
	str[i] = '\0';
	return (str);
}
