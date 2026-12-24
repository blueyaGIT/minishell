/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fix_redir.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	open_file(t_redir_file *file)
{
	int	fd;

	if (file->type == T_HEREDOC)
	{
		fd = file->heredoc_fd;
		file->heredoc_fd = -1;
		return (fd);
	}
	if (file->type == T_REDIR_IN)
		return (open(file->filename, O_RDONLY));
	if (file->type == T_APPEND)
		return (open(file->filename, O_CREAT | O_WRONLY | O_APPEND, 0644));
	return (open(file->filename, O_CREAT | O_WRONLY | O_TRUNC, 0644));
}

static bool	open_redir(t_redir *io, t_redir_file *file)
{
	int	*target;
	int	fd;

	if (file->ambiguous)
		return (ft_fprintf(STDERR_FILENO,
				"minishell: %s: ambiguous redirect\n", file->filename), false);
	fd = open_file(file);
	if (fd == -1)
		return (ft_fprintf(STDERR_FILENO, "minishell: %s: %s\n",
				file->filename, strerror(errno)), false);
	target = &io->fd_out;
	if (file->type == T_REDIR_IN || file->type == T_HEREDOC)
		target = &io->fd_in;
	if (*target != -1)
		close(*target);
	*target = fd;
	return (true);
}

/* opens from left to right and stops at the first error, like bash */
void	fix_redir(t_shell *shell)
{
	t_command		*cmd;
	t_redir_file	*file;

	cmd = shell->cmd_list;
	while (cmd)
	{
		file = NULL;
		if (cmd->io)
			file = cmd->io->files;
		while (file && !cmd->io->failed)
		{
			cmd->io->failed = !open_redir(cmd->io, file);
			file = file->next;
		}
		cmd = cmd->next;
	}
}
