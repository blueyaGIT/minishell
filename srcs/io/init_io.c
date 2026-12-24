/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_io.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_redir	*new_io(void)
{
	t_redir	*io;

	io = malloc(sizeof(t_redir));
	if (!io)
		return (NULL);
	io->files = NULL;
	io->failed = false;
	io->fd_in = -1;
	io->fd_out = -1;
	io->stdin_backup = -1;
	io->stdout_backup = -1;
	return (io);
}

t_redir_file	*add_redir_file(t_redir_file **list, t_token_type type)
{
	t_redir_file	*new;
	t_redir_file	*last;

	new = ft_calloc(1, sizeof(t_redir_file));
	if (!new)
		return (NULL);
	new->type = type;
	new->heredoc_fd = -1;
	if (!*list)
		return (*list = new, new);
	last = *list;
	while (last->next)
		last = last->next;
	last->next = new;
	return (new);
}

void	free_redir_files(t_redir_file *list)
{
	t_redir_file	*next;

	while (list)
	{
		next = list->next;
		if (list->heredoc_fd != -1)
			close(list->heredoc_fd);
		free(list->filename);
		free(list);
		list = next;
	}
}
