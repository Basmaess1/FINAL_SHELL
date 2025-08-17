/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 03:20:33 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/16 20:47:54 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

t_command	*init_command(void)
{
	t_command	*cmd;

	cmd = ft_malloc(sizeof(t_command));
	cmd->argv = ft_malloc(sizeof(char *) * 256);
	cmd->in_redir = NULL;
	cmd->out_redir = NULL;
	cmd->next = NULL;
	return (cmd);
}

t_token	*handle_redirection(t_command *cmd, t_token *tokens)
{
	t_token_type	redir_type;
	char			*remove;

	(void)remove;
	redir_type = tokens->type;
	tokens = tokens->next;
	if (!tokens || tokens->type != TK_WORD)
		return (tokens);
	remove = remove_quotes(tokens->value);
	if (redir_type == TK_LESS || redir_type == TK_HEREDOC)
		add_redirection(&cmd->in_redir, redir_type, tokens->value);
	else
		add_redirection(&cmd->out_redir, redir_type, tokens->value);
	remove = NULL;
	return (tokens->next);
}

void	add_command_to_list(t_command **head, t_command **curr, t_command *cmd)
{
	if (!*head)
		*head = cmd;
	else
		(*curr)->next = cmd;
	*curr = cmd;
}

t_token	*parse_single_command(t_command *cmd, t_token *tokens, int exit_status)
{
	int		argc;
	char	*expanded;
	int		redir_index;

	(void )redir_index;
	redir_index = 0;
	argc = 0;
	cmd->args_nbr = 0;
	while (tokens && tokens->type != TK_PIPE && tokens->type != TK_END)
	{
		if (tokens->type == TK_WORD)
		{
			if (tokens->quote_type == 1)
				expanded = ft_strdup(tokens->value);
			else
				expanded = expand_var(tokens->value, exit_status);
			cmd->argv[argc++] = expanded;
			cmd->args_nbr++;
			tokens = tokens->next;
		}
		else if (is_redirection(tokens->type))
			tokens = handle_redirection(cmd, tokens);
		else
			tokens = tokens->next;
	}
	cmd->argv[argc] = NULL;
	return (tokens);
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

// t_command	*init_command(void)
// {
// 	t_command	*cmd;

// 	cmd = ft_malloc(sizeof(t_command));
// 	cmd->argv = ft_malloc(sizeof(char *) * 256);
// 	cmd->redir = NULL;
// 	cmd->next = NULL;
// 	return (cmd);
// }

// t_token	*handle_redirection(t_command *cmd, t_token *tokens)
// {
// 	t_token_type	redir_type;
// 	char			*remove;

// 	(void)remove;
// 	redir_type = tokens->type;
// 	tokens = tokens->next;
// 	if (!tokens || tokens->type != TK_WORD)
// 		return (tokens);
// 	remove = remove_quotes(tokens->value);
// 	if (is_redirection(tokens->type))
// 		add_redirection(&cmd->redir, redir_type, tokens->value);
// 	remove = NULL;
// 	return (tokens->next);
// }

// void	add_command_to_list(t_command **head, t_command **curr, t_command *cmd)
// {
// 	if (!*head)
// 		*head = cmd;
// 	else
// 		(*curr)->next = cmd;
// 	*curr = cmd;
// }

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
// 			if (tokens->quote_type == 1)
// 				expanded = ft_strdup(tokens->value);
// 			else
// 				expanded = expand_var(tokens->value, exit_status);
// 			cmd->argv[argc++] = expanded;
// 			cmd->args_nbr++;
// 			tokens = tokens->next;
// 		}
// 		else if (is_redirection(tokens->type))
// 			tokens = handle_redirection(cmd, tokens);
// 		else
// 			tokens = tokens->next;
// 	}
// 	cmd->argv[argc] = NULL;
// 	return (tokens);
// }

// t_command	*parse_tokens(t_token *tokens, int exit_status)
// {
// 	t_command	*head;
// 	t_command	*curr;
// 	t_command	*cmd;

// 	head = NULL;
// 	curr = NULL;
// 	while (tokens && tokens->type != TK_END)
// 	{
// 		cmd = init_command();
// 		if (!cmd)
// 			return (NULL);
// 		tokens = parse_single_command(cmd, tokens, exit_status);
// 		add_command_to_list(&head, &curr, cmd);
// 		if (tokens && tokens->type == TK_PIPE)
// 			tokens = tokens->next;
// 	}
// 	return (head);
// }