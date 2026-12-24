/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_dollar.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 19:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/17 19:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	get_name_length(char *str)
{
	int	len;

	if (ft_isdigit(str[0]) || str[0] == '?')
		return (1);
	len = 0;
	while (ft_isalnum(str[len]) || str[len] == '_')
		len++;
	return (len);
}

static char	*get_value(t_expand *x, char *str, int len)
{
	char	*name;
	char	*value;

	if (str[0] == '?')
		return (ft_itoa(x->shell->last_exitcode));
	name = ft_substr(str, 0, len);
	if (!name)
		return (x->error = true, NULL);
	value = env_get(x->shell->env, name);
	free(name);
	return (value);
}

static void	add_split_value(t_expand *x, char *value)
{
	int	len;

	while (*value)
	{
		len = 0;
		while (value[len] && !ft_isspace(value[len]))
			len++;
		if (len > 0)
			add_text(x, value, len);
		value += len;
		if (*value)
			end_word(x);
		while (ft_isspace(*value))
			value++;
	}
}

/* str starts at the $; returns how many characters were used */
int	expand_dollar(t_expand *x, char *str)
{
	char	*value;
	int		len;

	if (!x->quote && (str[1] == '\'' || str[1] == '"'))
		return (1);
	len = get_name_length(str + 1);
	if (len == 0)
		return (add_text(x, "$", 1), 1);
	value = get_value(x, str + 1, len);
	if (value && x->split && !x->quote)
		add_split_value(x, value);
	else if (value)
		add_text(x, value, ft_strlen(value));
	free(value);
	return (len + 1);
}
