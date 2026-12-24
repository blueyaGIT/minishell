/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	process_heredocs(t_shell *shell)
{
	t_command		*cmd;
	t_redir_file	*file;

	cmd = shell->cmd_list;
	while (cmd)
	{
		file = NULL;
		if (cmd->io)
			file = cmd->io->files;
		while (file)
		{
			if (file->type == T_HEREDOC
				&& exec_heredoc(shell, file) != EXIT_SUCCESS)
				return (EXIT_FAILURE);
			file = file->next;
		}
		cmd = cmd->next;
	}
	return (EXIT_SUCCESS);
}
