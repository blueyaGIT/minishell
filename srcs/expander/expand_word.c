/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_word.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	expand_tilde(t_expand *x, char *raw)
{
	char	*home;

	if (raw[0] != '~' || (raw[1] != '\0' && raw[1] != '/'))
		return (0);
	home = env_get(x->shell->env, "HOME");
	if (!home)
		return (0);
	add_text(x, home, ft_strlen(home));
	free(home);
	return (1);
}

static int	expand_next(t_expand *x, char *raw)
{
	char	new_quote;

	new_quote = update_quote(x->quote, *raw);
	if (new_quote != x->quote)
	{
		x->quote = new_quote;
		add_text(x, "", 0);
		return (1);
	}
	if (*raw == '$' && x->quote != '\'')
		return (expand_dollar(x, raw));
	add_text(x, raw, 1);
	return (1);
}

/**
 * Expands one raw word: tilde, $VAR and $?, word splitting, quote removal.
 * One word can become 0, 1 or more words, so the result is an array.
 * Returns NULL if malloc failed.
 */
char	**expand_word(char *raw, t_shell *shell, bool split)
{
	t_expand	x;
	int			i;

	ft_memset(&x, 0, sizeof(x));
	x.shell = shell;
	x.split = split;
	x.words = ft_calloc(1, sizeof(char *));
	i = expand_tilde(&x, raw);
	while (raw[i])
		i += expand_next(&x, raw + i);
	end_word(&x);
	if (x.error || !x.words)
		return (ft_free_arr(x.words), NULL);
	return (x.words);
}

/* heredoc lines: only $ is special, quotes are normal characters */
char	*expand_heredoc_line(char *line, t_shell *shell)
{
	t_expand	x;
	int			i;

	ft_memset(&x, 0, sizeof(x));
	x.shell = shell;
	x.quote = '"';
	add_text(&x, "", 0);
	i = 0;
	while (line[i])
	{
		if (line[i] == '$')
			i += expand_dollar(&x, line + i);
		else
			add_text(&x, line + i++, 1);
	}
	if (x.error)
		return (free(x.word), NULL);
	return (x.word);
}
