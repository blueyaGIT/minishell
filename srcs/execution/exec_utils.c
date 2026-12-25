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
	int				status;

	status = EXIT_SUCCESS;
	set_heredoc_signals();
	cmd = shell->cmd_list;
	while (cmd && status == EXIT_SUCCESS)
	{
		file = NULL;
		if (cmd->io)
			file = cmd->io->files;
		while (file && status == EXIT_SUCCESS)
		{
			if (file->type == T_HEREDOC)
				status = exec_heredoc(shell, file);
			file = file->next;
		}
		cmd = cmd->next;
	}
	set_prompt_signals();
	if (g_signal == SIGINT)
		return (g_signal = 0, 130);
	return (status);
}
