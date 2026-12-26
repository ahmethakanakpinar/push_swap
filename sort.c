/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 20:03:43 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/26 16:48:52 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_three(t_stack *a, t_stack *b)
{
	if (a->data[0] > a->data[1] && a->data[0] > a->data[2])
		do_op(a, b, "ra");
	else if (a->data[1] > a->data[0] && a->data[1] > a->data[2])
		do_op(a, b, "rra");
	if (a->data[0] > a->data[1])
		do_op(a, b, "sa");
}

void	sort_small(t_stack *a, t_stack *b)
{
	if (a->size == 2)
	{
		do_op(a, b, "sa");
		return ;
	}
	while (a->size > 3)
	{
		rotate_to_top(a, b, 'a', b->size);
		do_op(a, b, "pb");
	}
	sort_three(a, b);
	while (b->size > 0)
		do_op(a, b, "pa");
}

static void	rotate_b(t_stack *a, t_stack *b, int chunk)
{
	int	limit;

	limit = b->size + chunk;
	if (a->size > 0 && a->data[0] > limit && a->data[a->size - 1] > limit)
		do_op(a, b, "rr");
	else
		do_op(a, b, "rb");
}

static void	push_chunks(t_stack *a, t_stack *b, int chunk)
{
	while (a->size > 0)
	{
		if (a->data[0] <= b->size + chunk)
		{
			do_op(a, b, "pb");
			if (b->data[0] < b->size)
				rotate_b(a, b, chunk);
		}
		else if (a->data[a->size - 1] <= b->size + chunk)
			do_op(a, b, "rra");
		else
			do_op(a, b, "ra");
	}
}

void	sort_big(t_stack *a, t_stack *b)
{
	push_chunks(a, b, a->size / 25 + 10);
	while (b->size > 0)
	{
		rotate_to_top(a, b, 'b', b->size - 1);
		do_op(a, b, "pa");
	}
}
