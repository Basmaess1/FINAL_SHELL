/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 09:38:19 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/16 11:21:34 by bessabri         ###   ########.fr       */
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
	int			i;
	long long	nbr;
	int			signe;
	int			digit;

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
		if(str[i] < '0' || str[i] > '9')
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
	write(2, "minishell: exit: ", 17);
	write(2, arg, ft_strlen(arg));
	if (code == 2)
	{
		write(2, ": numeric argument required\n", 28);
	}
	else
	{
		write(2, "too many arguments\n", 19);
		exit(1);//exit b 1 ela 9bal exitcode
	}
	if (code == 2)
	{
		ft_free_all();
		exit(2);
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
	return ((int)exit_val);
}

void	exit_fct(t_command *liste)
{
	int	exit_val;
	write(1, "exit\n", 5);//khass twrite hna 9bal madkhal
	if (liste->args_nbr == 1)
	{
		write(2, "exit\n", 5);
		ft_free_all();
		exit(0);
	}
	if (liste->args_nbr > 2)
		return (exit_error(NULL, 1));
	exit_val = parse_exit_arg(liste->argv[1]);
	if (exit_val == -1)
		return ;
	ft_free_all();
	exit(exit_val);
}
