/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 09:38:19 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/18 20:57:38 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static int	check_overflow(long long nbr, int digit, int signe)
{
	if (signe == 1)
		return (nbr > LLONG_MAX / 10
			|| (nbr == LLONG_MAX / 10 && digit > LLONG_MAX % 10));
	return (nbr > -(LLONG_MIN / 10)
		|| (nbr == -(LLONG_MIN / 10) && digit > -(LLONG_MIN % 10)));
}

long long	ft_atoi(char *str, int *flag)
{
	long long	nbr;

	int (i), (digit), (signe);
	i = 0;
	nbr = 0;
	signe = 1;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			signe = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		if (str[i] < '0' || str[i] > '9')
			return (*flag = 0, 1);
		digit = str[i] - '0';
		if (check_overflow(nbr, digit, signe))
			return (*flag = 1, 0);
		nbr = nbr * 10 + digit;
		i++;
	}
	if (str[i] != '\0')
		*flag = 1;
	return (nbr * signe);
}

static void	exit_error(char *arg, int code)
{
	write(2, "exit: ", 6);
	write(2, arg, ft_strlen(arg));
	if (code == 2)
	{
		write(2, ": numeric argument required\n", 28);
		ft_free_all();
		exit(2);
	}
	else
	{
		write(2, "too many arguments\n", 19);
		exit(1);
	}
}

static int	parse_exit_arg(char *arg)
{
	int			flag;
	long long	exit_val;

	flag = 0;
	exit_val = ft_atoi(arg, &flag);
	if (flag)
	{
		exit_error(arg, 2);
		return (-1);
	}
	return(exit_val);
}

void	exit_fct(t_command *liste)
{
	int	exit_val;

	if (liste->args_nbr == 1)
	{
		write(2, "exit\n", 5);
		ft_free_all();
		exit(0);
	}
	else 
	{
		write(2, "exit\n", 5);
		exit_val = parse_exit_arg(liste->argv[1]);
		if (exit_val == -1)
			return ;
		if (liste->args_nbr > 2)
		{
			write(2, liste->argv[0], ft_strlen(liste->argv[0]));
			write(2, ": too many arguments\n", 21);
			exit (1);
		}
		ft_free_all();
	}
	exit(exit_val);
}
