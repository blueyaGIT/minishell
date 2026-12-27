/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dalbano <dalbano@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 14:42:10 by dalbano           #+#    #+#             */
/*   Updated: 2026/12/27 12:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENV_H
# define ENV_H

# include "minishell.h"

typedef struct s_shell	t_shell;

void					env_init(t_shell *shell, char **envp);
char					*env_get(char **envp, char *key);
int						env_idx(char **envp, char *key);
bool					set_env_var(t_shell *shell, char *key, char *value);
char					**refresh_env(t_shell *shell, int size);
char					**copy_env(char **env);
char					**build_envp(char **env);
void					check_shlvl(t_shell *shell);

#endif /* ENV_H */