/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 00:25:51 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/20 22:13:27 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int	check_n(t_command *liste, int *flag)
{
	int	i;
	int	j;

	i = 1;
	while (i < liste->args_nbr)
	{
		if (liste->argv[i][0] == '-' && liste->argv[i][1] != '\0')
		{
			j = 1;
			while (liste->argv[i][j] && liste->argv[i][j] == 'n')
				j++;
			if (liste->argv[i][j] != 'n' && liste->argv[i][j])
				return (i);
			if (liste->argv[i][j] == '\0')
			{
				*flag = 1;
				i++;
			}
		}
		else
			return (i);
	}
	return (i);
}

int	ft_echo(t_command *liste)
{
	int			i;
	int			flag;
	t_command	*l;

	l = liste;
	flag = 0;
	i = check_n(l, &flag);
	while (i < l->args_nbr)
	{
		write(1, l->argv[i], ft_strlen(l->argv[i]));
		if (i + 1 < l->args_nbr)
			write(1, " ", 1);
		i++;
	}
	if (flag == 0)
		write(1, "\n", 1);
	return (0);
}
