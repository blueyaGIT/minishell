/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* appends to the current word; an empty text still starts a word ("") */
void	add_text(t_expand *x, char *text, size_t len)
{
	char	*new;
	size_t	old_len;

	old_len = 0;
	if (x->word)
		old_len = ft_strlen(x->word);
	new = malloc(old_len + len + 1);
	if (!new)
	{
		x->error = true;
		return ;
	}
	if (x->word)
		ft_memcpy(new, x->word, old_len);
	ft_memcpy(new + old_len, text, len);
	new[old_len + len] = '\0';
	free(x->word);
	x->word = new;
}

/* moves the current word into the result array */
void	end_word(t_expand *x)
{
	if (!x->word)
		return ;
	if (!add_to_array(&x->words, x->word))
		x->error = true;
	x->word = NULL;
}
