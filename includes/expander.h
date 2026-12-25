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

typedef struct s_expand
{
	t_shell	*shell;
	char	**words;
	char	*word;
	char	quote;
	bool	split;
	bool	error;
}	t_expand;

char	**expand_word(char *raw, t_shell *shell, bool split);
char	*expand_heredoc_line(char *line, t_shell *shell);
int		expand_dollar(t_expand *x, char *str);
void	add_text(t_expand *x, char *text, size_t len);
void	end_word(t_expand *x);

#endif /* EXPANDER_H */
