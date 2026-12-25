/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 14:44:47 by dalbano           #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	read_heredoc_input(t_shell *shell, int temp_fd, t_redir_file *file)
{
	char	*line;
	char	*expanded;

	while (1)
	{
		line = readline("> ");
		if (!line || g_signal == SIGINT
			|| ft_strcmp(line, file->filename) == 0)
		{
			free(line);
			break ;
		}
		if (file->expand)
		{
			expanded = expand_heredoc_line(line, shell);
			free(line);
			line = expanded;
		}
		if (!line)
			break ;
		ft_putendl_fd(line, temp_fd);
		free(line);
	}
}

static int	create_heredoc_file(t_shell *shell, t_redir_file *file,
		char *temp_file)
{
	int	temp_fd;

	temp_fd = open_heredoc_temp(temp_file);
	if (temp_fd == -1)
		return (EXIT_FAILURE);
	read_heredoc_input(shell, temp_fd, file);
	close(temp_fd);
	if (g_signal == SIGINT)
		return (EXIT_FAILURE);
	return (EXIT_SUCCESS);
}

int	exec_heredoc(t_shell *shell, t_redir_file *file)
{
	char	*temp_file;
	int		result;

	temp_file = generate_temp_filename();
	if (!temp_file)
		return (EXIT_FAILURE);
	result = create_heredoc_file(shell, file, temp_file);
	if (result == EXIT_SUCCESS)
	{
		file->heredoc_fd = open(temp_file, O_RDONLY);
		if (file->heredoc_fd == -1)
		{
			perror("heredoc temp file read");
			result = EXIT_FAILURE;
		}
	}
	unlink(temp_file);
	free(temp_file);
	return (result);
}
