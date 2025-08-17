/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbenhssi <nbenhssi@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 00:24:17 by nbenhssi          #+#    #+#             */
/*   Updated: 2025/08/16 20:53:58 by nbenhssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int	fct(t_command *liste, t_env_struct *env_struct)
{
	int	status;

	status = 0;
	if (liste->next != NULL)
	{
		status = pipe_time(liste, env_struct);
	}
	else
	{
		if (has_redirections(liste))
			status = execute_single_with_redirections(liste, env_struct);
		else
		{
			if (is_builtin(liste->argv[0]))
				status = execute_builtin(liste, env_struct);
			else
			{
				status = ft_execute_command(liste, env_struct);
			}
		}
		return (status);
	}
	return (status);
}
