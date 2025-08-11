/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 03:20:33 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/10 11:46:08 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

t_command	*init_command(void)
{
	t_command	*cmd;

	cmd = malloc(sizeof(t_command));
	if (!cmd)
		return (NULL);
	cmd->argv = malloc(sizeof(char *) * 256);
	if (!cmd->argv)
	{
		free(cmd);
		return (NULL);
	}
	cmd->in_redir = NULL;
	cmd->out_redir = NULL;
	cmd->next = NULL;
	return (cmd);
}

t_token	*handle_redirection(t_command *cmd, t_token *tokens)
{
	t_token_type	redir_type;
	char			*remove;

	redir_type = tokens->type;
	tokens = tokens->next;
	if (!tokens || tokens->type != TK_WORD)
		return (tokens);
	remove = remove_quotes(tokens->value);
	if (redir_type == TK_LESS || redir_type == TK_HEREDOC)
		add_redirection(&cmd->in_redir, redir_type, tokens->value);
	else
		add_redirection(&cmd->out_redir, redir_type, tokens->value);
	free(remove);
	return (tokens->next);
}

t_token	*parse_single_command(t_command *cmd, t_token *tokens, int exit_status)
{
	int		argc;
	char	*expanded;

	argc = 0;
	cmd->args_nbr = 0;
	while (tokens && tokens->type != TK_PIPE && tokens->type != TK_END)
	{
		if (tokens->type == TK_WORD )
		{
			if (tokens->quote_type == 1)
			{
				expanded = ft_strdup(tokens->value);
			}
			else
			{
				expanded = expand_var(tokens->value, exit_status);
			}
			cmd->argv[argc++] = expanded;
			cmd->args_nbr++;
			tokens = tokens->next;
		}
		else if (tokens->type == TK_GREAT || tokens->type == TK_DGREAT
			|| tokens->type == TK_LESS || tokens->type == TK_HEREDOC)
		{
			tokens = handle_redirection(cmd, tokens);
		}
		else
		{
			tokens = tokens->next;
		}
	}
	cmd->argv[argc] = NULL;
	return (tokens);
}
// t_token	*parse_single_command(t_command *cmd, t_token *tokens, int exit_status)
// {
// 	int		argc;
// 	char	*expanded;

// 	argc = 0;
// 	cmd->args_nbr = 0;
// 	while (tokens && tokens->type != TK_PIPE && tokens->type != TK_END)
// 	{
// 		if (tokens->type == TK_WORD)
// 		{
// 			expanded = expand_var(tokens->value, exit_status);
// 			cmd->argv[argc++] = expanded;
// 			cmd->args_nbr++;
// 			tokens = tokens->next;
// 		}
// 		else if (tokens->type == TK_GREAT || tokens->type == TK_DGREAT
// 			|| tokens->type == TK_LESS || tokens->type == TK_HEREDOC)
// 		{
// 			tokens = handle_redirection(cmd, tokens);
// 		}
// 		else
// 			tokens = tokens->next;
// 	}
// 	cmd->argv[argc] = NULL;
// 	return (tokens);
// }

void	add_command_to_list(t_command **head, t_command **curr, t_command *cmd)
{
	if (!*head)
		*head = cmd;
	else
		(*curr)->next = cmd;
	*curr = cmd;
}

t_command	*parse_tokens(t_token *tokens, int exit_status)
{
	t_command	*head;
	t_command	*curr;
	t_command	*cmd;

	head = NULL;
	curr = NULL;
	while (tokens && tokens->type != TK_END)
	{
		cmd = init_command();
		if (!cmd)
			return (NULL);
		tokens = parse_single_command(cmd, tokens, exit_status);
		add_command_to_list(&head, &curr, cmd);
		if (tokens && tokens->type == TK_PIPE)
			tokens = tokens->next;
	}
	return (head);
}

// t_token *parse_single_command(t_command *cmd, t_token *tokens, int exit_status)
// {
//     int argc;
//     char *remove;
//     char *expanded;
//     argc = 0;
//     cmd->args_nbr = 0;
//     while (tokens && tokens->type != TK_PIPE && tokens->type != TK_END)
//     {
//         if (tokens->type == TK_WORD)
//         {
//             remove = remove_quotes(tokens->value);
//             if (remove)
//                 expanded = expand_var(remove, exit_status);
//             else
//                 expanded = expand_var(tokens->value, exit_status);
//             if (remove)
//             {
//                 cmd->argv[argc++] = expanded;
//                 cmd->args_nbr++;
//             }
//             else
//             {
//                 cmd->argv[argc++] = expanded;
//                 cmd->args_nbr++;
//             }
//             if (remove)
//                 free(remove);
//             tokens = tokens->next;
//         }
//         else if (tokens->type == TK_GREAT || tokens->type == TK_DGREAT ||
//                  tokens->type == TK_LESS || tokens->type == TK_HEREDOC)
//         {
//             tokens = handle_redirection(cmd, tokens);
//         }
//         else
//         {
//             tokens = tokens->next;
//         }
//     }
//     cmd->argv[argc] = NULL;
//     return (tokens);
// }
// t_command *parse_tokens(t_token *tokens)
// {
// 	t_command *head; 
// 	t_command *curr;
//     t_command *cmd;
//     int argc;
//     curr = NULL;
//     head = NULL;
// 	while (tokens && tokens->type != TK_END)
// 	{
// 		cmd = malloc(sizeof(t_command));
// 		if (!cmd)
// 			return (NULL);
// 		cmd->argv = malloc(sizeof(char *) * 256);
// 		cmd->in_redir = NULL;
// 		cmd->out_redir = NULL;
// 		cmd->next = NULL;
// 		argc = 0;
// 		while (tokens && tokens->type != TK_PIPE && tokens->type != TK_END)
// 		{
// 			if (tokens->type == TK_WORD)
// 			{
// 				cmd->argv[argc++] = ft_strdup(tokens->value);
// 				tokens = tokens->next;
// 			}
// 			else if (tokens->type == TK_GREAT || tokens->type == TK_DGREAT || tokens->type == TK_LESS || tokens->type == TK_HEREDOC)
// 			{
// 				t_token_type redir_type = tokens->type;
// 				tokens = tokens->next;
// 				if (!tokens || tokens->type != TK_WORD)
// 					break;
// 				if (redir_type == TK_LESS || redir_type == TK_HEREDOC)
// 					add_redirection(&cmd->in_redir, redir_type, tokens->value);
// 				else
// 					add_redirection(&cmd->out_redir, redir_type, tokens->value);
// 				tokens = tokens->next;
// 			}
// 			else
// 			{
// 				tokens = tokens->next;
// 			}
// 		}
// 		cmd->argv[argc] = NULL;
// 		if (!head)
// 			head = cmd;
// 		else
// 			curr->next = cmd;
// 		curr = cmd;
// 		if (tokens && tokens->type == TK_PIPE)
// 			tokens = tokens->next;
// 	}
// 	return (head);
// }
