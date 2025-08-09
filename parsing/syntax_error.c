/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_error.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 06:25:51 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/09 06:39:42 by bessabri         ###   ########.fr       */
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

int is_redirection(t_token_type type) 
{
    return (type == TK_GREAT || type == TK_LESS || type == TK_DGREAT || type == TK_HEREDOC);
}

int check_syntax(t_token *token) 
{
    const char *val;

    if (!token)
        return (0);
    if (token->type == TK_PIPE) 
    {
        ft_putstr_fd("minishell: syntax error near unexpected token `|`\n", 2);
        return (1);
    }
    while (token && token->type != TK_END) 
    {
        if (token->type == TK_PIPE && token->next && token->next->type == TK_PIPE) 
        {
            ft_putstr_fd("minishell: syntax error near unexpected token `|`\n", 2);
            return (1);
        }
        if (is_redirection(token->type)) 
        {
            if (!token->next || token->next->type == TK_END || token->next->type != TK_WORD) 
            {
                if (token->next && token->next->value)
                    val = token->next->value;
                else
                    val = "newline";
                fprintf(stderr, "minishell: syntax error near unexpected token `%s`\n", val);
                return (1);
            }
        }
        if (token->type == TK_PIPE) 
        {
            if (!token->next || token->next->type == TK_END) 
            {
                ft_putstr_fd("minishell: syntax error near unexpected token `|`\n", 2);
                return (1);
            }
            if (token->next->type != TK_WORD)
            {
                if (token->next->value)
                    val = token->next->value;
                else
                    val = "newline";
                fprintf(stderr, "minishell: syntax error near unexpected token `%s`\n", val);
                return (1);
            }
        }
        
        token = token->next;
    }
    return (0);
}
