/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/26 12:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANDER_H
# define EXPANDER_H

# include "minishell.h"

/*
 * state while expanding one raw word
 * words: finished words, NULL-terminated
 * word:  word being built; NULL = no word started yet, "" = empty word
 * quote: current quote state (0, '\'' or '"')
 * split: split unquoted variable values at spaces
 * error: a malloc failed somewhere
 */
typedef struct s_expand
{
	t_shell	*shell;
	char	**words;
	char	*word;
	char	quote;
	bool	split;
	bool	error;
}	t_expand;

char	**expand_word(t_shell *shell, char *raw, bool split);
char	*expand_heredoc_line(t_shell *shell, char *line);
int		expand_dollar(t_expand *x, char *str);
void	add_text(t_expand *x, char *text, size_t len);
void	end_word(t_expand *x);

#endif /* EXPANDER_H */
