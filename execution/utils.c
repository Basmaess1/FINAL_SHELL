/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 02:39:18 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/13 11:54:18 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int	ft_strlen1(const char *s, int flag)
{
	int	j;
	int	size;

	j = 0;
	size = 0;
	while (s[j] && s[j] != '=')
		j++;
	if (flag == 1)
	{
		if (s[j] == '=')
			j++;
		while (s[j])
		{
			size++;
			j++;
		}
	}
	else
		size = j;
	return (size);
}

static void	copy_string_part(char *dest, const char *src, int flag)
{
	int	i;
	int	start;

	i = 0;
	start = 0;
	if (flag == 1)
	{
		while (src[start] && src[start] != '=')
			start++;
		if (src[start] == '=')
			start++;
	}
	while (src[start] && (flag == 1 || src[start] != '='))
	{
		dest[i] = src[start];
		i++;
		start++;
	}
	dest[i] = '\0';
}

char	*ft_strdup1(const char *s, int flag)
{
	char	*str;

	str = ft_malloc(sizeof(char) * (ft_strlen1(s, flag) + 1));
	if (!str)
		return (NULL);
	copy_string_part(str, s, flag);
	return (str);
}

void setup_signals(void)
{
    signal(SIGINT, sig_handler);
    signal(SIGQUIT, SIG_IGN);
}
