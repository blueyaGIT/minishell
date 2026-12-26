/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 12:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/26 12:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*expand_heredoc_line(t_shell *shell, char *line)
{
	t_expand	x;
	int			i;

	ft_memset(&x, 0, sizeof(x));
	x.shell = shell;
	x.quote = '"';
	add_text(&x, "", 0);
	i = 0;
	while (line[i] && !x.error)
	{
		if (line[i] == '$')
			i += expand_dollar(&x, line + i);
		else
			add_text(&x, line + i++, 1);
	}
	if (x.error)
		return (NULL);
	return (x.word);
}
