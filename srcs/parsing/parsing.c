/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * Turns shell->input into shell->cmd_list.
 * Returns true if there is something to execute. Otherwise last_exitcode is
 * 2 on a syntax error, 1 if malloc failed and unchanged on an empty line.
 */
bool	parse_input(t_shell *shell)
{
	t_token	*tokens;

	tokens = NULL;
	if (!valid_quotes(shell->input))
		return (shell->last_exitcode = 2, false);
	if (!lexer(shell->input, &tokens))
		return (free_tokens(tokens), shell->last_exitcode = 1, false);
	if (!tokens)
		return (false);
	if (!valid_syntax(tokens))
		return (free_tokens(tokens), shell->last_exitcode = 2, false);
	shell->cmd_list = build_commands(tokens, shell);
	free_tokens(tokens);
	if (!shell->cmd_list)
		return (shell->last_exitcode = 1, false);
	return (true);
}
