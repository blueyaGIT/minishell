/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc.h                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lkloters <lkloters@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 12:00:00 by lkloters          #+#    #+#             */
/*   Updated: 2026/12/24 12:00:00 by lkloters         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GC_H
# define GC_H

# include <stdlib.h>

typedef struct s_shell	t_shell;

typedef struct s_gc
{
	void		*ptr;
	struct s_gc	*next;
}	t_gc;

typedef enum e_scope
{
	GC_LINE,
	GC_SHELL
}	t_scope;

t_gc	**gc_get_list(t_shell *shell, t_scope scope);
void	*gc_add(t_shell *shell, void *ptr, t_scope scope);
void	*gc_malloc(t_shell *shell, size_t size, t_scope scope);
void	gc_free(t_shell *shell, void *ptr, t_scope scope);
void	gc_free_scope(t_shell *shell, t_scope scope);
void	gc_free_all(t_shell *shell);

#endif
