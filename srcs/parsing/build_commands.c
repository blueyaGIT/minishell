/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_commands.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* bash does not split the value in: export A=$VAR */
static bool	is_export_assignment(t_command *cmd, char *word)
{
	int	i;

	if (!cmd->cmd || ft_strcmp(cmd->cmd, "export") != 0)
		return (false);
	i = 0;
	while (ft_isalnum(word[i]) || word[i] == '_')
		i++;
	return (i > 0 && !ft_isdigit(word[0]) && word[i] == '=');
}

static bool	add_words(t_command *cmd, char *raw, t_shell *shell)
{
	char	**words;
	bool	ok;
	int		i;

	words = expand_word(raw, shell, !is_export_assignment(cmd, raw));
	if (!words)
		return (false);
	ok = true;
	i = 0;
	while (words[i])
	{
		if (!cmd->cmd)
			cmd->cmd = words[i];
		else if (!add_to_array(&cmd->args, words[i]))
			ok = false;
		i++;
	}
	free(words);
	return (ok);
}

static bool	start_next_command(t_command **cmd, t_command **list)
{
	if (*cmd)
		(*cmd)->pipe_flag = true;
	*cmd = add_command(list);
	return (*cmd != NULL);
}

t_command	*build_commands(t_token *token, t_shell *shell)
{
	t_command	*list;
	t_command	*cmd;
	bool		ok;

	list = NULL;
	cmd = NULL;
	ok = start_next_command(&cmd, &list);
	while (token && ok)
	{
		if (token->type == T_PIPE)
			ok = start_next_command(&cmd, &list);
		else if (token->type == T_WORD)
			ok = add_words(cmd, token->value, shell);
		else
		{
			ok = add_redirection(cmd, token->type, token->next->value, shell);
			token = token->next;
		}
		token = token->next;
	}
	if (!ok)
		return (free_command_list(list), NULL);
	return (list);
}
