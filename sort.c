/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 20:03:43 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/24 00:27:46 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Sorts exactly 3 numbers in at most 2 instructions: the biggest one goes
** to the bottom first, then the top two are swapped if needed. */
static void	sort_three(t_stack *a, t_stack *b)
{
	if (a->data[0] > a->data[1] && a->data[0] > a->data[2])
		do_op(a, b, "ra");
	else if (a->data[1] > a->data[0] && a->data[1] > a->data[2])
		do_op(a, b, "rra");
	if (a->data[0] > a->data[1])
		do_op(a, b, "sa");
}

/* For 2 to 5 numbers. The smallest ones go to b until 3 are left in a,
** those 3 are sorted, then b comes back on top. Values are ranks 0..n-1
** (see index_values), so the smallest value left in a is always b->size. */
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

/* Called right after pb, when the pushed value is one of the smaller ones
** of the window: it goes to the bottom of b. If a's next move is ra anyway
** (its top and bottom are both outside the window), rr does both at once. */
static void	rotate_b(t_stack *a, t_stack *b, int chunk)
{
	int	limit;

	limit = b->size + chunk;
	if (a->size > 0 && a->data[0] > limit && a->data[a->size - 1] > limit)
		do_op(a, b, "rr");
	else
		do_op(a, b, "rb");
}

/* Phase 1: moves every value from a to b. The window is the ranks up to
** b->size + chunk, so it slides up as b fills. If the top of a is inside
** the window it goes to b; if only the bottom is, rra brings it up;
** otherwise ra. Big values stay near the top of b, small ones go down. */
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

/* For more than 5 numbers. After phase 1, a is empty and b holds the ranks
** 0..n-1, so the biggest value left in b is always b->size - 1. Phase 2
** brings it to the top of b and pushes it to a, until b is empty. */
void	sort_big(t_stack *a, t_stack *b)
{
	push_chunks(a, b, a->size / 25 + 10);
	while (b->size > 0)
	{
		rotate_to_top(a, b, 'b', b->size - 1);
		do_op(a, b, "pa");
	}
}
