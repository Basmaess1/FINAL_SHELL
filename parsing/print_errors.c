/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_errors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 00:45:59 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/10 00:54:21 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	put_error(const char *msg)
{
	write(2, msg, ft_strlen(msg));
}

int	syntax_error(const char *msg, const char *token)
{
	put_error("minishell: syntax error ");
	if (token)
	{
		put_error("near unexpected token `");
		put_error(token);
		put_error("'\n");
	}
	else if (msg)
	{
		put_error(msg);
		put_error("\n");
	}
	return (1);
}
