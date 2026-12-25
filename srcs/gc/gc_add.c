/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_add.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 12:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/25 12:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_gc	**gc_get_list(t_shell *shell, t_scope scope)
{
	if (scope == GC_LINE)
		return (&shell->gc_line);
	return (&shell->gc_shell);
}

void	*gc_add(t_shell *shell, void *ptr, t_scope scope)
{
	t_gc	**list;
	t_gc	*node;

	if (ptr == NULL)
		return (NULL);
	node = (t_gc *)malloc(sizeof(t_gc));
	if (node == NULL)
	{
		free(ptr);
		return (NULL);
	}
	list = gc_get_list(shell, scope);
	node->ptr = ptr;
	node->next = *list;
	*list = node;
	return (ptr);
}

void	*gc_malloc(t_shell *shell, size_t size, t_scope scope)
{
	return (gc_add(shell, malloc(size), scope));
}
