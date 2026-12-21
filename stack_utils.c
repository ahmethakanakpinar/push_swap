/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 11:42:31 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/21 11:42:31 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	has_duplicates(t_stack *s)
{
	int	i;
	int	j;

	i = 0;
	while (i < s->size)
	{
		j = i + 1;
		while (j < s->size)
		{
			if (s->data[i] == s->data[j])
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

void	free_stacks(t_stack *a, t_stack *b)
{
	free(a->data);
	free(b->data);
}

/* Any invalid input ends here: free everything, then print "Error"
** followed by a newline on the standard error, as the subject asks. */
void	error_exit(t_stack *a, t_stack *b)
{
	free_stacks(a, b);
	ft_putendl_fd("Error", 2);
	exit(1);
}
