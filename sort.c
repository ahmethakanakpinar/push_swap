/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 20:03:43 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/22 20:03:43 by aakpinar         ###   ########.fr       */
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
