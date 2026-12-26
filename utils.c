/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 11:55:12 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/26 16:48:52 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	put_line(int fd, char *str)
{
	int	len;

	len = 0;
	while (str[len] != '\0')
		len++;
	write(fd, str, len);
	write(fd, "\n", 1);
}

int	str_equal(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] != '\0' && s1[i] == s2[i])
		i++;
	return (s1[i] == s2[i]);
}

int	is_sorted(t_stack *s)
{
	int	i;

	i = 0;
	while (i < s->size - 1)
	{
		if (s->data[i] > s->data[i + 1])
			return (0);
		i++;
	}
	return (1);
}

void	free_stacks(t_stack *a, t_stack *b)
{
	free(a->data);
	free(b->data);
}

void	error_exit(t_stack *a, t_stack *b)
{
	free_stacks(a, b);
	put_line(2, "Error");
	exit(1);
}
