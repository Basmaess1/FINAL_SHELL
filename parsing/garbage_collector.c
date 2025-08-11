/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage_collector.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bessabri <bessabri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 21:08:24 by bessabri          #+#    #+#             */
/*   Updated: 2025/08/11 23:19:12 by bessabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

t_gc    *get_head(void)
{
	static t_gc head;
	return (&head);
}

void    *ft_malloc(size_t size)
{
	t_gc *node;
	void    *addr;
	node = malloc(sizeof(t_gc));
	addr = malloc(size);
	if ((!node) || (!addr))
	{
		if (node)
			free(node);
		else
			free(addr);
		ft_free_all();
		exit(2);
	}
	node->ptr = addr;
	node->next = NULL;
	ft_lstadd_back(node);
	return (addr);
}

void	ft_free_all(void)
{
	t_gc	*head;
	t_gc	*curr;
	t_gc	*tmp;
	

	head = get_head();
	curr = head->next;
	while (curr)
	{
		tmp = curr->next;
		if (curr->ptr)
			free(curr->ptr);
		free(curr);
		curr = tmp;
	}
}
// int main()
// {
// 	char *str;
// 	str = ft_malloc(12);
// 	str = "basma\n";
// 	int i =0;
// 	while (i < 10)
// 	{
// 		printf("%s\n",str);
// 		i++;
// 	}
// }