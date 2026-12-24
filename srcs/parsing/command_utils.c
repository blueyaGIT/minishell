/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_command	*add_command(t_command **list)
{
	t_command	*new;
	t_command	*last;

	new = ft_calloc(1, sizeof(t_command));
	if (!new)
		return (NULL);
	new->args = ft_calloc(1, sizeof(char *));
	if (!new->args)
		return (free(new), NULL);
	if (!*list)
		return (*list = new, new);
	last = *list;
	while (last->next)
		last = last->next;
	last->next = new;
	new->prev = last;
	return (new);
}

/* takes ownership of str: it is freed if it cannot be added */
bool	add_to_array(char ***array, char *str)
{
	char	**new;
	int		len;

	len = ft_arrlen(*array);
	new = ft_calloc(len + 2, sizeof(char *));
	if (!new)
		return (free(str), false);
	if (*array)
		ft_memcpy(new, *array, len * sizeof(char *));
	new[len] = str;
	free(*array);
	*array = new;
	return (true);
}
