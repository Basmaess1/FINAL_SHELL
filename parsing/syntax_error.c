/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_error.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 06:25:51 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/12 11:47:54 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

// static	void	print_syntax_error(char *token_str)
// {
// 	ft_putstr_fd("minishell: syntax error near unexpected token `", 2);
// 	ft_putstr_fd(token_str, 2);
// 	ft_putstr_fd("`\n", 2);
// }

// static void	print_newline_error(void)
// {
// 	ft_putstr_fd("minishell: syntax error near unexpected token `newline`\n", 2);
// }

// static int	check_pipe_syntax(t_token *token)
// {
// 	if (token->next && token->next->type == TK_PIPE)
// 	{
// 		print_syntax_error("|");
// 		return (1);
// 	}
// 	/*Check for pipe at end or followed by non-word*/
// 	if (!token->next || token->next->type == TK_END)
// 	{
// 		print_syntax_error("|");
// 		return (1);
// 	}	
// 	if (token->next->type != TK_WORD)
// 	{
// 		if (token->next->value)
// 			print_syntax_error(token->next->value);
// 		else
// 			print_newline_error();
// 		return (1);
// 	}
// 	return (0);
// }

// static int	check_redirection_syntax(t_token *token)
// {
// 	if (!token->next || token->next->type == TK_END
// 		|| token->next->type != TK_WORD)
// 	{
// 		if (token->next && token->next->value)
// 			print_syntax_error(token->next->value);
// 		else
// 			print_newline_error();
// 		return (1);
// 	}
// 	return (0);
// }

// int	check_syntax(t_token *token)
// {
// 	if (!token)
// 		return (0);
// 	if (token->type == TK_PIPE)
// 	{
// 		print_syntax_error("|");
// 		return (1);
// 	}
// 	while (token && token->type != TK_END)
// 	{
// 		if (token->type == TK_PIPE)
// 		{
// 			if (check_pipe_syntax(token))
// 				return (1);
// 		}
// 		else if (is_redirection(token->type))
// 		{
// 			if (check_redirection_syntax(token))
// 				return (1);
// 		}	
// 		token = token->next;
// 	}
// 	return (0);
// }


int check_syntax(t_token *token) 
{
    const char *val;

    if (!token)
        return (0);
    if (token->type == TK_PIPE) 
    {
        fprintf(stderr, "minishell: syntax error near unexpected token `|`\n");
        return (1);
    }
    while (token) 
    {
        if (token->type == TK_PIPE && token->next && token->next->type == TK_PIPE) 
        {
            fprintf(stderr, "minishell: syntax error near unexpected token `|`\n");
            return (1);
        }
        if (is_redirection(token->type)) 
        {
            if (!token->next || token->next->type != TK_WORD) 
            {
                if (token->next && token->next->value)
                    val = token->next->value;
                else
                    val = "newline";
                fprintf(stderr, "minishell: syntax error near unexpected token `%s`\n", val);
                return (1);
            }
        }
        if (token->type == TK_PIPE && (token->next->type != TK_WORD && !is_redirection(token->next->type)))
        {
            fprintf(stderr, "minishell: syntax error near unexpected token `|`\n");
            return (1);
        }
        token = token->next;
    }
    return (0);
}
// int check_syntax(t_token *token)
// {
// 	const char *val;

// 	if (!token)
// 		return (0);
// 	if (token->type == TK_PIPE) 
// 	{
// 		ft_putstr_fd("minishell: syntax error near unexpected token `|`\n", 2);
// 		return (1);
// 	}
// 	while (token && token->type != TK_END) 
// 	{
// 		if (token->type == TK_PIPE && token->next && token->next->type == TK_PIPE) 
// 		{
// 			ft_putstr_fd("minishell: syntax error near unexpected token `|`\n", 2);
// 			return (1);
// 		}
// 		if (is_redirection(token->type)) 
// 		{
// 			if (!token->next || token->next->type == TK_END || token->next->type != TK_WORD) 
// 			{
// 				if (token->next && token->next->value)
// 					val = token->next->value;
// 				else
// 				ft_putstr_fd("minishell: syntax error near unexpected token `newline`\n", 2);
// 				return (1);
// 			}
// 		}
// 		if (token->type == TK_PIPE) 
// 		{
// 			if (!token->next || token->next->type == TK_END) 
// 			{
// 				ft_putstr_fd("minishell: syntax error near unexpected token `|`\n", 2);
// 				return (1);
// 			}
// 			if (token->next->type != TK_WORD)
// 			{
// 				if (token->next->value)
// 					val = token->next->value;
// 				else
// 				ft_putstr_fd("minishell: syntax error near unexpected token `newline`\n", 2);
// 				return (1);
// 			}
// 		}
// 		token = token->next;
// 	}
// 	return (0);
// }
