/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 11:55:12 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/22 20:02:14 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Writes str and a newline to fd (1: standard output, 2: standard error). */
void	put_line(int fd, char *str)
{
	int	len;

	len = 0;
	while (str[len] != '\0')
		len++;
	write(fd, str, len);
	write(fd, "\n", 1);
}

/* Returns 1 if s1 and s2 are exactly the same string, 0 otherwise. */
int	str_equal(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] != '\0' && s1[i] == s2[i])
		i++;
	return (s1[i] == s2[i]);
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
	put_line(2, "Error");
	exit(1);
}
