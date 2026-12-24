/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_error.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	set_exit_code(t_shell *shell, int code)
{
	if (shell)
		shell->last_exitcode = code;
	g_ecode = code;
}

int	print_error(const char *message, t_shell *shell)
{
	(ft_fprintf(STDERR_FILENO, "%s\n", message));
	set_exit_code(shell, 2);
	return (1);
}
