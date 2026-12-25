/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_commands.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/25 12:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static bool	is_export_assignment(t_command *cmd, char *word)
{
	int	i;

	if (!cmd->argv[0] || ft_strcmp(cmd->argv[0], "export") != 0)
		return (false);
	i = 0;
	while (ft_isalnum(word[i]) || word[i] == '_')
		i++;
	return (i > 0 && !ft_isdigit(word[0]) && word[i] == '=');
}

static bool	add_word(t_shell *shell, t_command *cmd, char *raw)
{
	char	**words;
	int		i;

	words = expand_word(shell, raw, !is_export_assignment(cmd, raw));
	if (!words)
		return (false);
	i = 0;
	while (words[i])
	{
		if (!append_arg(shell, &cmd->argv, words[i]))
			return (false);
		i++;
	}
	return (true);
}

t_command	*build_commands(t_shell *shell, t_token *token)
{
	t_command	*list;
	t_command	*cmd;

	list = NULL;
	cmd = new_command(shell, &list);
	while (cmd && token)
	{
		if (token->type == T_PIPE)
			cmd = new_command(shell, &list);
		else if (token->type == T_WORD)
		{
			if (!add_word(shell, cmd, token->value))
				return (NULL);
		}
		else
		{
			if (!add_redir(shell, cmd, token->type, token->next->value))
				return (NULL);
			token = token->next;
		}
		token = token->next;
	}
	if (!cmd)
		return (NULL);
	return (list);
}
