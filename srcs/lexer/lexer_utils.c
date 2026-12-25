/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	update_quote(char quote, char c)
{
	if (!quote && (c == '\'' || c == '"'))
		return (c);
	if (quote == c)
		return (0);
	return (quote);
}

bool	is_operator(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

bool	is_redirection(t_token_type type)
{
	return (type == T_REDIR_IN || type == T_REDIR_OUT
		|| type == T_APPEND || type == T_HEREDOC);
}

bool	append_token(t_shell *shell, t_token **tokens, t_token_type type,
		char *value)
{
	t_token	*new;
	t_token	*last;

	if (!value)
		return (false);
	new = gc_malloc(shell, sizeof(t_token), GC_LINE);
	if (!new)
		return (false);
	new->type = type;
	new->value = value;
	new->next = NULL;
	if (!*tokens)
	{
		*tokens = new;
		return (true);
	}
	last = *tokens;
	while (last->next)
		last = last->next;
	last->next = new;
	return (true);
}
