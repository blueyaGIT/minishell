/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_redirection.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*remove_quotes(char *raw)
{
	char	*result;
	char	quote;
	char	new_quote;
	int		len;

	result = ft_strdup(raw);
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

static void	set_heredoc(t_redir_file *file, char *raw)
{
	file->filename = remove_quotes(raw);
	file->expand = (!ft_strchr(raw, '\'') && !ft_strchr(raw, '"'));
}

/* a target must be exactly one word, otherwise it is ambiguous (> $UNSET) */
static void	set_filename(t_redir_file *file, char *raw, t_shell *shell)
{
	char	**words;

	words = expand_word(raw, shell, true);
	if (!words)
		return ;
	file->ambiguous = (ft_arrlen(words) != 1);
	if (file->ambiguous)
		file->filename = ft_strdup(raw);
	else
		file->filename = ft_strdup(words[0]);
	ft_free_arr(words);
}

bool	add_redirection(t_command *cmd, t_token_type type, char *raw,
		t_shell *shell)
{
	t_redir_file	*file;

	if (!cmd->io)
		cmd->io = new_io();
	if (!cmd->io)
		return (false);
	file = add_redir_file(&cmd->io->files, type);
	if (!file)
		return (false);
	if (type == T_HEREDOC)
		set_heredoc(file, raw);
	else
		set_filename(file, raw, shell);
	return (file->filename != NULL);
}
