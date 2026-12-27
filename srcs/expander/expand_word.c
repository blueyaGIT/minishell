/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_word.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/26 12:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	expand_tilde(t_expand *x, char *raw)
{
	char	*home;

	if (raw[0] != '~' || (raw[1] != '\0' && raw[1] != '/'))
		return (0);
	home = gc_add(x->shell, env_get(x->shell->env, "HOME"), GC_LINE);
	if (!home)
		return (0);
	add_text(x, home, ft_strlen(home));
	return (1);
}

static int	expand_char(t_expand *x, char *str)
{
	char	new_quote;

	new_quote = update_quote(x->quote, *str);
	if (new_quote != x->quote)
	{
		x->quote = new_quote;
		add_text(x, "", 0);
		return (1);
	}
	if (*str == '$' && x->quote != '\'')
		return (expand_dollar(x, str));
	add_text(x, str, 1);
	return (1);
}

char	**expand_word(t_shell *shell, char *raw, bool split)
{
	t_expand	x;
	int			i;

	ft_memset(&x, 0, sizeof(x));
	x.shell = shell;
	x.split = split;
	x.words = gc_malloc(shell, sizeof(char *), GC_LINE);
	if (!x.words)
		return (NULL);
	x.words[0] = NULL;
	i = expand_tilde(&x, raw);
	while (raw[i] && !x.error)
		i += expand_char(&x, raw + i);
	end_word(&x);
	if (x.error)
		return (NULL);
	return (x.words);
}
