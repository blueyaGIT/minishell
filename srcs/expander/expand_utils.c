/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/26 12:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	add_text(t_expand *x, char *text, size_t len)
{
	char	*new;
	size_t	old_len;

	old_len = 0;
	if (x->word)
		old_len = ft_strlen(x->word);
	new = gc_malloc(x->shell, old_len + len + 1, GC_LINE);
	if (!new)
	{
		x->error = true;
		return ;
	}
	if (x->word)
		ft_memcpy(new, x->word, old_len);
	ft_memcpy(new + old_len, text, len);
	new[old_len + len] = '\0';
	x->word = new;
}

void	end_word(t_expand *x)
{
	if (!x->word)
		return ;
	if (!append_arg(x->shell, &x->words, x->word))
		x->error = true;
	x->word = NULL;
}
