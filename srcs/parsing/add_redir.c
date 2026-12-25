/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_redir.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/25 12:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*remove_quotes(t_shell *shell, char *raw)
{
	char	*result;
	char	quote;
	char	new_quote;
	int		len;

	result = gc_malloc(shell, ft_strlen(raw) + 1, GC_LINE);
	if (!result)
		return (NULL);
	quote = 0;
	len = 0;
	while (*raw)
	{
		new_quote = update_quote(quote, *raw);
		if (new_quote == quote)
			result[len++] = *raw;
		quote = new_quote;
		raw++;
	}
	result[len] = '\0';
	return (result);
}

static bool	set_heredoc(t_shell *shell, t_redir_file *file, char *raw)
{
	file->filename = remove_quotes(shell, raw);
	file->expand = (!ft_strchr(raw, '\'') && !ft_strchr(raw, '"'));
	return (file->filename != NULL);
}

static bool	set_filename(t_shell *shell, t_redir_file *file, char *raw)
{
	char	**words;

	words = expand_word(shell, raw, true);
	if (!words)
		return (false);
	file->ambiguous = (!words[0] || words[1]);
	if (file->ambiguous)
		file->filename = raw;
	else
		file->filename = words[0];
	return (true);
}

bool	add_redir(t_shell *shell, t_command *cmd, t_token_type type,
		char *raw)
{
	t_redir_file	*file;
	t_redir_file	**last;
	bool			ok;

	file = gc_malloc(shell, sizeof(t_redir_file), GC_LINE);
	if (!file)
		return (false);
	ft_memset(file, 0, sizeof(t_redir_file));
	file->type = type;
	file->heredoc_fd = -1;
	if (type == T_HEREDOC)
		ok = set_heredoc(shell, file, raw);
	else
		ok = set_filename(shell, file, raw);
	if (!ok)
		return (false);
	last = &cmd->redirs;
	while (*last)
		last = &(*last)->next;
	*last = file;
	return (true);
}
