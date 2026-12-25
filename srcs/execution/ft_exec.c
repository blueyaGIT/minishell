/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exec.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 14:46:13 by dalbano           #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	prep_cmd(t_shell *shell, t_command *cmd)
{
	int	ecode;

	if (cmd && cmd->io && !check_io(cmd->io))
		kill_shell(shell, EXIT_FAILURE);
	if (!cmd->cmd)
		kill_shell(shell, EXIT_SUCCESS);
	fds_init(shell->cmd_list, cmd);
	if (!refresh_pipes(cmd->io))
		kill_shell(shell, EXIT_FAILURE);
	kill_fds(shell->cmd_list, false);
	if (ft_strchr(cmd->cmd, '/') == NULL)
	{
		ecode = exec_builtin(shell, cmd);
		if (ecode != 127)
			kill_shell(shell, ecode);
		ecode = exec_sys(shell, cmd);
		if (ecode != 127)
			kill_shell(shell, ecode);
	}
	ecode = exec_local(shell, cmd);
	kill_shell(shell, ecode);
	return (ecode);
}

int	exec_builtin(t_shell *shell, t_command *instr)
{
	int	temp;

	temp = 127;
	if (ft_strncmp(instr->cmd, "pwd", 4) == 0)
		temp = exec_pwd(shell);
	else if (ft_strncmp(instr->cmd, "env", 4) == 0)
		temp = exec_env(shell, instr->args);
	else if (ft_strncmp(instr->cmd, "exit", 5) == 0)
		temp = exec_exit(shell, instr->args);
	else if (ft_strncmp(instr->cmd, "cd", 3) == 0)
		temp = exec_cd(shell, instr->args);
	else if (ft_strncmp(instr->cmd, "echo", 5) == 0)
		temp = exec_echo(instr->args);
	else if (ft_strncmp(instr->cmd, "export", 7) == 0)
		temp = exec_export(shell, instr->args);
	else if (ft_strncmp(instr->cmd, "unset", 6) == 0)
		temp = exec_unset(shell, instr->args);
	shell->last_exitcode = temp;
	return (temp);
}

static int	check_data(t_shell *shell)
{
	int	status;

	if (!shell || !shell->cmd_list)
		return (EXIT_SUCCESS);
	status = process_heredocs(shell);
	if (status != EXIT_SUCCESS)
		return (status);
	fix_redir(shell);
	if (!shell->cmd_list->cmd && !shell->cmd_list->pipe_flag)
	{
		if (shell->cmd_list->io && !check_io(shell->cmd_list->io))
			return (EXIT_FAILURE);
		return (EXIT_SUCCESS);
	}
	if (!pipes_init(shell))
		return (EXIT_FAILURE);
	return (127);
}

int	ft_exec(t_shell *shell)
{
	int	temp;

	temp = check_data(shell);
	if (temp != 127)
		return (temp);
	if (!shell->cmd_list->pipe_flag && !shell->cmd_list->prev
		&& check_io(shell->cmd_list->io))
	{
		refresh_pipes(shell->cmd_list->io);
		temp = exec_builtin(shell, shell->cmd_list);
		refresh_io(shell->cmd_list->io);
	}
	if (temp != 127)
		return (temp);
	temp = make_children(shell);
	if (temp == 127 && shell->cmd_list->cmd)
		ft_printf("minishell: command not found: %s\n", shell->cmd_list->cmd);
	return (temp);
}
