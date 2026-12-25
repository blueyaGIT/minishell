/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_free.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 12:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/25 12:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	gc_free(t_shell *shell, void *ptr, t_scope scope)
{
	t_gc	**link;
	t_gc	*node;

	link = gc_get_list(shell, scope);
	while (*link && (*link)->ptr != ptr)
		link = &(*link)->next;
	if (*link == NULL)
		return ;
	node = *link;
	*link = node->next;
	free(node->ptr);
	free(node);
}

void	gc_free_scope(t_shell *shell, t_scope scope)
{
	t_gc	**list;
	t_gc	*node;
	t_gc	*next;

	list = gc_get_list(shell, scope);
	node = *list;
	while (node)
	{
		next = node->next;
		free(node->ptr);
		free(node);
		node = next;
	}
	*list = NULL;
}

void	gc_free_all(t_shell *shell)
{
	gc_free_scope(shell, GC_LINE);
	gc_free_scope(shell, GC_SHELL);
}
