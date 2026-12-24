/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static bool	has_unclosed_quote(char *input)
{
	char	quote;

	quote = 0;
	while (*input)
		quote = update_quote(quote, *input++);
	return (quote != 0);
}

static char	*find_unexpected_token(t_token *token)
{
	t_token_type	prev;

	prev = T_PIPE;
	while (token)
	{
		if (token->type != T_WORD && is_redirection(prev))
			return (token->value);
		if (token->type == T_PIPE && prev == T_PIPE)
			return (token->value);
		prev = token->type;
		token = token->next;
	}
	if (prev != T_WORD)
		return ("newline");
	return (NULL);
}

bool	valid_quotes(char *input)
{
	if (!has_unclosed_quote(input))
		return (true);
	ft_putendl_fd("minishell: syntax error: unclosed quote", STDERR_FILENO);
	return (false);
}

bool	valid_syntax(t_token *tokens)
{
	char	*unexpected;

	unexpected = find_unexpected_token(tokens);
	if (!unexpected)
		return (true);
	ft_fprintf(STDERR_FILENO,
		"minishell: syntax error near unexpected token `%s'\n", unexpected);
	return (false);
}
