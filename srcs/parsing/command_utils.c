/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/25 12:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_command	*new_command(t_shell *shell, t_command **list)
{
	t_command	*new;
	t_command	*last;

	new = gc_malloc(shell, sizeof(t_command), GC_LINE);
	if (!new)
		return (NULL);
	new->argv = gc_malloc(shell, sizeof(char *), GC_LINE);
	if (!new->argv)
		return (NULL);
	new->argv[0] = NULL;
	new->redirs = NULL;
	new->next = NULL;
	if (!*list)
	{
		*list = new;
		return (new);
	}
	last = *list;
	while (last->next)
		last = last->next;
	last->next = new;
	return (new);
}

bool	append_arg(t_shell *shell, char ***argv, char *str)
{
	char	**new;
	int		len;
	int		i;

	len = ft_arrlen(*argv);
	new = gc_malloc(shell, sizeof(char *) * (len + 2), GC_LINE);
	if (!new)
		return (false);
	i = 0;
	while (i < len)
	{
		new[i] = (*argv)[i];
		i++;
	}
	new[len] = str;
	new[len + 1] = NULL;
	*argv = new;
	return (true);
}
