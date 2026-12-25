/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dalbano <dalbano@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 14:43:11 by dalbano           #+#    #+#             */
/*   Updated: 2025/09/24 18:13:02 by dalbano          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIGNALS_H
# define SIGNALS_H

# include "minishell.h"

void	set_signal(int sig, void (*handler)(int));
void	set_prompt_signals(void);
void	set_parent_signals(void);
void	set_child_signals(void);
void	set_heredoc_signals(void);

#endif
