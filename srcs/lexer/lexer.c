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

static int	get_token_length(char *str, t_token_type *type)
{
	if (str[0] == '|')
		return (*type = T_PIPE, 1);
	if (str[0] == '<' && str[1] == '<')
		return (*type = T_HEREDOC, 2);
	if (str[0] == '<')
		return (*type = T_REDIR_IN, 1);
	if (str[0] == '>' && str[1] == '>')
		return (*type = T_APPEND, 2);
	if (str[0] == '>')
		return (*type = T_REDIR_OUT, 1);
	*type = T_WORD;
	return (get_word_length(str));
}

static bool	add_token(t_shell *shell, t_token **tokens, int *i)
{
	char			*start;
	t_token_type	type;
	int				len;
	char			*value;

	start = shell->input + *i;
	len = get_token_length(start, &type);
	value = gc_add(shell, ft_substr(start, 0, len), GC_LINE);
	if (!append_token(shell, tokens, type, value))
		return (false);
	*i += len;
	return (true);
}

t_token	*lexer(t_shell *shell)
{
	t_token	*tokens;
	int		i;

	tokens = NULL;
	i = 0;
	while (shell->input[i])
	{
		if (ft_isspace(shell->input[i]))
			i++;
		else if (!add_token(shell, &tokens, &i))
			return (NULL);
	}
	return (tokens);
}
