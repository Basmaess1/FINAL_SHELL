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

long long ft_atoi(char *str, int *flag)
{
    int i;
    long long nbr;
    int signe;
    int digit;

    nbr = 0;
    signe = 1;
    i = 0;
    if(str[i] == '-')
    {
        signe = -1;
        i++;
    }
    while(str[i] >= '0' && str[i] <= '9')
    {
        digit = str[i] - '0';
        if (signe == 1)
        {
            if (nbr > LLONG_MAX / 10 || 
                (nbr == LLONG_MAX / 10 && digit > LLONG_MAX % 10))
            {
                *flag = 1;
                return (0);
            }
        }
        else
        {
            if (nbr > -(LLONG_MIN / 10) || 
                (nbr == -(LLONG_MIN / 10) && digit > -(LLONG_MIN % 10)))
            {
                *flag = 1;
                return (0);
            }
        }
        nbr = nbr * 10 + digit;
        i++;
    }
    if(str[i] != '\0')
    {
        *flag = 1;
    }
	return (nbr * signe);
}


void exit_fct(t_command *liste)
{
	int	flag;
	int	exit_val;
    char **str;
    int j=0;

	flag = 0;
	exit_val = 0;
	if (liste->args_nbr > 1)
	{
        str = ft_split(liste->argv[1], ' ');
        while(str[j])
        {
            exit_val = ft_atoi(str[j], &flag);
            if (flag == 1)
		    {
                write(2, "minishell: exit: ", 17);
                write(2, liste->argv[1], ft_strlen(liste->argv[1]));
                write(2, ": numeric argument required\n", 28);
			    exit(2);
		    }
            if (str[1] || liste->args_nbr > 2)
            {
                write(2, "minishell: exit: too many arguments\n", 36);
			    return ;
            }
            else
            {
                write(2, "exit\n", 5);
	        	exit(exit_val);
            }
            j++;      
        }
	// 	if (liste->args_nbr > 2)
	// 	{
	// 		write(2, "minishell: exit: too many arguments\n", 36);
	// 		return ;
	// 	}
	// 	else
	// 	{
	// 		exit_val = ft_atoi(liste->argv[1], &flag);
	// 		if (flag == 1)
	// 		{
    //             write(2, "minishell: exit: ", 17);
    //             write(2, liste->argv[1], ft_strlen(liste->argv[1]));
    //             write(2, ": numeric argument required\n", 28);
	// 			exit(2);
	// 		}
	// 		else
	// 		{
	// 			write(2, "exit\n", 5);
	// 			exit(exit_val);
	// 		}
	// 	}
	// }
    }
    else
	{
		write(2, "exit\n", 5);
		exit(0); // status d last cmd 
	 }
}
