/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static bool	is_operator(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

static t_token_type	get_operator_type(char *input)
{
	if (input[0] == '|')
		return (T_PIPE);
	if (input[0] == '<' && input[1] == '<')
		return (T_HEREDOC);
	if (input[0] == '>' && input[1] == '>')
		return (T_APPEND);
	if (input[0] == '<')
		return (T_REDIR_IN);
	return (T_REDIR_OUT);
}

static int	get_word_length(char *input)
{
	int		len;
	char	quote;

	len = 0;
	quote = 0;
	while (input[len])
	{
		quote = update_quote(quote, input[len]);
		if (!quote && (ft_isspace(input[len]) || is_operator(input[len])))
			break ;
		len++;
	}
	return (len);
}

static bool	add_next_token(t_token **tokens, char *input, int *i)
{
	t_token_type	type;
	int				len;

	if (is_operator(input[*i]))
	{
		type = get_operator_type(input + *i);
		len = 1 + (type == T_HEREDOC || type == T_APPEND);
	}
	else
	{
		type = T_WORD;
		len = get_word_length(input + *i);
	}
	if (!add_token(tokens, type, ft_substr(input, *i, len)))
		return (false);
	*i += len;
	return (true);
}

bool	lexer(char *input, t_token **tokens)
{
	int	i;

	i = 0;
	while (input[i])
	{
		if (ft_isspace(input[i]))
			i++;
		else if (!add_next_token(tokens, input, &i))
			return (false);
	}
	return (true);
}
