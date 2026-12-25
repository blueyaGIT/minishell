/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_input.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 12:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/25 12:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static bool	is_empty_line(char *input)
{
	while (*input)
	{
		if (!ft_isspace(*input))
			return (false);
		input++;
	}
	return (true);
}

static bool	valid_quotes(char *input)
{
	char	quote;

	quote = 0;
	while (*input)
		quote = update_quote(quote, *input++);
	if (quote == 0)
		return (true);
	ft_putendl_fd("minishell: syntax error: unclosed quote", STDERR_FILENO);
	return (false);
}

bool	valid_input(t_shell *shell)
{
	if (is_empty_line(shell->input))
		return (false);
	if (!valid_quotes(shell->input))
		return (shell->last_exitcode = 2, false);
	return (true);
}
