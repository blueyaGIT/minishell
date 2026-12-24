/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   io.h                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef IO_H
# define IO_H

# include "minishell.h"

bool			check_io(t_redir *io);
bool			refresh_io(t_redir *io);
void			fix_redir(t_shell *shell);
t_redir			*new_io(void);
t_redir_file	*add_redir_file(t_redir_file **list, t_token_type type);
void			free_redir_files(t_redir_file *list);

#endif /* IO_H */
