/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers_lists.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 02:42:24 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/12 10:05:22 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

t_redir	*add_redirection(t_redir **redir_list,
	t_token_type type, char *filename)
{
	t_redir	*new;
	t_redir	*cur;

	new = ft_malloc(sizeof(t_redir));
	if (!new)
		return (NULL);
	new->type = type;
	new->filename = ft_strdup(filename);
	new->next = NULL;
	if (!*redir_list)
		*redir_list = new;
	else
	{
		cur = *redir_list;
		while (cur->next)
			cur = cur->next;
		cur->next = new;
	}
	return (new);
}

t_token	*add_token(t_token **last, char *value, t_token_type type)
{
	t_token	*new;

	new = ft_malloc(sizeof(t_token));
	// if (!new)
	// 	return (NULL);
	new->value = value;
	new->type = type;
	new->quote_type = 0;
	new->next = NULL;
	if (*last)
		(*last)->next = new;
	*last = new;
	return (new);
}
void	ft_lstadd_back(t_gc *new)
{
	t_gc	*last;
	t_gc	*head;
	head = get_head();

	if (!new)
		return ;
	if ((*head).next == NULL)
	{
		(*head).next = new;
		return ;
	}
	last = (*head).next;
	while (last->next)
		last = last->next;
	last->next = new;
}
