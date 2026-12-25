/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 14:47:37 by dalbano           #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(int argc, char *argv[], char **envp)
{
	t_shell	shell;

	(void)argv;
	if (argc != 1)
		return (ft_putendl_fd("Usage: ./minishell", 2), 1);
	ft_memset(&shell, 0, sizeof(t_shell));
	shell_init(&shell, envp);
	while (1)
	{
		set_prompt_signals();
		shell.input = read_line(PROMPT);
		if (g_signal == SIGINT)
		{
			shell.last_exitcode = 130;
			g_signal = 0;
		}
		if (!shell.input)
			break ;
		if (parse_input(&shell))
			shell.last_exitcode = ft_exec(&shell);
		reload_shell(&shell);
	}
	ft_putendl_fd("exit", 2);
	kill_shell(&shell, shell.last_exitcode);
	return (0);
}
