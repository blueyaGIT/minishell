/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANDER_H
# define EXPANDER_H

# include "minishell.h"

/**
 * words: finished words          word:  word being built, NULL = none yet
 * quote: open quote or 0         split: split unquoted values at spaces
 */
typedef struct s_expand
{
	char	**words;
	char	*word;
	char	quote;
	bool	split;
	bool	error;
	t_shell	*shell;
}	t_expand;

char	**expand_word(char *raw, t_shell *shell, bool split);
char	*expand_heredoc_line(char *line, t_shell *shell);
int		expand_dollar(t_expand *x, char *str);
void	add_text(t_expand *x, char *text, size_t len);
void	end_word(t_expand *x);

#endif /* EXPANDER_H */
