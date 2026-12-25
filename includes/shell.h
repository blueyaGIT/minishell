/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 14:43:07 by dalbano           #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SHELL_H
# define SHELL_H

# include "minishell.h"
# include "gc.h"

typedef enum e_token_type
{
	T_WORD,
	T_PIPE,
	T_REDIR_IN,
	T_REDIR_OUT,
	T_APPEND,
	T_HEREDOC,
}						t_token_type;

typedef struct s_token
{
	t_token_type		type;
	char				*value;
	struct s_token		*next;
}						t_token;

/* for a heredoc, filename is the delimiter */
typedef struct s_redir_file
{
	char				*filename;
	t_token_type		type;
	bool				expand;
	bool				ambiguous;
	int					heredoc_fd;
	struct s_redir_file	*next;
}						t_redir_file;

typedef struct s_redir
{
	t_redir_file		*files;
	bool				failed;
	int					fd_in;
	int					fd_out;
	int					stdin_backup;
	int					stdout_backup;
}						t_redir;

/* cmd is the command name, args only the arguments after it */
typedef struct s_command
{
	char				*cmd;
	char				*cpath;
	char				**args;
	bool				pipe_flag;
	int					*pipe_fd;
	t_redir				*io;
	struct s_command	*next;
	struct s_command	*prev;
}						t_command;

typedef struct s_shell
{
	t_gc				*gc_line;
    t_gc				*gc_shell;
	char				*input;
	char				**env;
	t_command			*cmd_list;
	bool				has_error;
	int					amount_here;
	int					last_exitcode;
	pid_t				pid;
}						t_shell;

bool					shell_init(t_shell *shell, char **envp);
t_shell					*get_shell(void);
int						kill_shell(t_shell *shell, int ecode);
void					refresh_shell(t_shell *shell);
void					ft_free_shell(t_shell *shell);
void					reload_shell(t_shell *shell);
void					free_command_list(t_command *cmd_list);

#endif /* SHELL_H */
