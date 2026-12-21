/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 11:41:25 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/21 11:42:31 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft/libft.h"

typedef struct s_stack
{
	int	*data;
	int	size;
}	t_stack;

void	parse_args(int argc, char **argv, t_stack *a, t_stack *b);
int		has_duplicates(t_stack *s);
void	free_stacks(t_stack *a, t_stack *b);
void	error_exit(t_stack *a, t_stack *b);

#endif
