/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 20:02:14 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/22 20:02:14 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Runs an instruction and prints its name: this is push_swap's output. */
void	do_op(t_stack *a, t_stack *b, char *op)
{
	apply_op(a, b, op);
	put_line(1, op);
}

/* Returns the position of value in s (0 is the top). */
int	index_of(t_stack *s, int value)
{
	int	i;

	i = 0;
	while (i < s->size && s->data[i] != value)
		i++;
	return (i);
}

/* Rotates stack a or b (name is 'a' or 'b') until value is on top. If value
** is in the upper half, ra/rb is shorter; otherwise rra/rrb is. */
void	rotate_to_top(t_stack *a, t_stack *b, char name, int value)
{
	t_stack	*s;
	char	*op;

	s = a;
	if (name == 'b')
		s = b;
	if (name == 'a' && index_of(s, value) <= s->size / 2)
		op = "ra";
	else if (name == 'a')
		op = "rra";
	else if (index_of(s, value) <= s->size / 2)
		op = "rb";
	else
		op = "rrb";
	while (s->data[0] != value)
		do_op(a, b, op);
}
