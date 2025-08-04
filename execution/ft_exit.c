/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-06-29 09:38:19 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/07/08 22:40:18 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

long long int ft_atoi(char *str)
{
	int i;
	int nbr;
	int signe;

	nbr = 0;
	signe = 1;
	i = 0;
	if(str[i] == '-')
	{
		signe = -1;
		nbr = -nbr;
		i++;
	}
	while(str[i] >= '0' && str[i] <= '9')
	{
		nbr = nbr * 10;
		nbr += str[i] - '0';
		i++;
	}
	if(str && (str[i] < '0' || str[i] > '9'))
		return (LLONG_MAX);
	return (nbr*signe);
}

void exit_fct(t_command *liste)
{
	write(3, "exit\n", 5);
	if (liste->args_nbr > 1)
	{
		if (liste->args_nbr > 2)
		{
			write(3,"minishell: exit: too many arguments\n", 32);
			exit(1);
		}
		else
			if (ft_atoi(liste->argv[1]) >  LLONG_MAX || ft_atoi(liste->argv[1]) < LLONG_MIN)
			{
				printf("bash: exit: %d: numeric argument required\n", atoi(liste->argv[1]));
				exit(1);
			}
		else
			exit(atoi(liste->argv[1]));
	}
	else
	{
		write(3, "exit\n", 5);
		exit(0);
	}
}
