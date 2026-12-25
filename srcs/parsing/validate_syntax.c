/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_syntax.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*find_syntax_error(t_token *token)
{
	t_token_type	prev;

	prev = T_PIPE;
	while (token)
	{
		if (is_redirection(prev) && token->type != T_WORD)
			return (token->value);
		if (prev == T_PIPE && token->type == T_PIPE)
			return (token->value);
		prev = token->type;
		token = token->next;
	}
	if (prev != T_WORD)
		return ("newline");
	return (NULL);
}

bool	valid_syntax(t_shell *shell, t_token *tokens)
{
	char	*error;

	error = find_syntax_error(tokens);
	if (!error)
		return (true);
	ft_fprintf(STDERR_FILENO,
		"minishell: syntax error near unexpected token `%s'\n", error);
	shell->last_exitcode = 2;
	return (false);
}
