/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 20:02:14 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/22 20:02:14 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap(t_stack *s)
{
	int	tmp;

	if (s->size < 2)
		return ;
	tmp = s->data[0];
	s->data[0] = s->data[1];
	s->data[1] = tmp;
}

/* Moves the top element of from onto the top of to. */
static void	push(t_stack *from, t_stack *to)
{
	int	i;

	if (from->size == 0)
		return ;
	i = to->size;
	while (i > 0)
	{
		to->data[i] = to->data[i - 1];
		i--;
	}
	to->data[0] = from->data[0];
	to->size++;
	from->size--;
	i = 0;
	while (i < from->size)
	{
		from->data[i] = from->data[i + 1];
		i++;
	}
}

/* The top element goes to the bottom, the others move up by one. */
static void	rotate(t_stack *s)
{
	int	first;
	int	i;

	if (s->size < 2)
		return ;
	first = s->data[0];
	i = 0;
	while (i < s->size - 1)
	{
		s->data[i] = s->data[i + 1];
		i++;
	}
	s->data[s->size - 1] = first;
}

/* The bottom element goes to the top, the others move down by one. */
static void	reverse_rotate(t_stack *s)
{
	int	last;
	int	i;

	if (s->size < 2)
		return ;
	last = s->data[s->size - 1];
	i = s->size - 1;
	while (i > 0)
	{
		s->data[i] = s->data[i - 1];
		i--;
	}
	s->data[0] = last;
}

/* Runs the instruction named op: sa, sb, ss, pa, pb, ra, rb, rr, rra, rrb
** or rrr. This is the only place where the instructions are defined. */
void	apply_op(t_stack *a, t_stack *b, char *op)
{
	if (str_equal(op, "sa") || str_equal(op, "ss"))
		swap(a);
	if (str_equal(op, "sb") || str_equal(op, "ss"))
		swap(b);
	if (str_equal(op, "pa"))
		push(b, a);
	if (str_equal(op, "pb"))
		push(a, b);
	if (str_equal(op, "ra") || str_equal(op, "rr"))
		rotate(a);
	if (str_equal(op, "rb") || str_equal(op, "rr"))
		rotate(b);
	if (str_equal(op, "rra") || str_equal(op, "rrr"))
		reverse_rotate(a);
	if (str_equal(op, "rrb") || str_equal(op, "rrr"))
		reverse_rotate(b);
}
