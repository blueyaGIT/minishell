/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/25 12:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include "minishell.h"

bool		parse_input(t_shell *shell);
bool		valid_input(t_shell *shell);
bool		valid_syntax(t_shell *shell, t_token *tokens);
t_command	*build_commands(t_shell *shell, t_token *token);
t_command	*new_command(t_shell *shell, t_command **list);
bool		append_arg(t_shell *shell, char ***argv, char *str);
bool		add_redir(t_shell *shell, t_command *cmd, t_token_type type,
				char *raw);

#endif /* PARSING_H */
