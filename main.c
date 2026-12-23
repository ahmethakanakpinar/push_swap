/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 11:41:25 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/24 00:27:46 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Replaces every value with its rank: 0 for the smallest, n - 1 for the
** biggest. The sorting code only works with these ranks. b is still empty,
** so its array holds the ranks for a moment before they are copied to a. */
static void	index_values(t_stack *a, t_stack *b)
{
	int	i;
	int	j;

	i = 0;
	while (i < a->size)
	{
		b->data[i] = 0;
		j = 0;
		while (j < a->size)
		{
			if (a->data[j] < a->data[i])
				b->data[i]++;
			j++;
		}
		i++;
	}
	i = 0;
	while (i < a->size)
	{
		a->data[i] = b->data[i];
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_stack	a;
	t_stack	b;

	if (argc < 2)
		return (0);
	parse_args(argc, argv, &a, &b);
	if (!is_sorted(&a))
	{
		index_values(&a, &b);
		if (a.size <= 5)
			sort_small(&a, &b);
		else
			sort_big(&a, &b);
	}
	free_stacks(&a, &b);
	return (0);
}
