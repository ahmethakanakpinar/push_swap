/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 11:42:31 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/26 16:48:52 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <limits.h>
#include "push_swap.h"

static int	count_numbers(int argc, char **argv)
{
	int	count;
	int	i;
	int	j;

	count = 0;
	i = 1;
	while (i < argc)
	{
		j = 0;
		while (argv[i][j])
		{
			if (argv[i][j] != ' ' && (j == 0 || argv[i][j - 1] == ' '))
				count++;
			j++;
		}
		i++;
	}
	return (count);
}

static int	parse_int(char *str, int *out)
{
	long	result;
	int		sign;

	result = 0;
	sign = 1;
	if (*str == '+' || *str == '-')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	if (*str == '\0' || *str == ' ')
		return (0);
	while (*str != '\0' && *str != ' ')
	{
		if (*str < '0' || *str > '9')
			return (0);
		result = result * 10 + (*str - '0');
		if (result * sign > INT_MAX || result * sign < INT_MIN)
			return (0);
		str++;
	}
	*out = (int)(result * sign);
	return (1);
}

static int	parse_arg(char *arg, t_stack *a)
{
	int	i;
	int	found;

	i = 0;
	found = 0;
	while (arg[i] != '\0')
	{
		if (arg[i] == ' ')
			i++;
		else
		{
			if (!parse_int(arg + i, &a->data[a->size]))
				return (0);
			a->size++;
			found = 1;
			while (arg[i] != '\0' && arg[i] != ' ')
				i++;
		}
	}
	return (found);
}

static int	has_duplicates(t_stack *s)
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

void	parse_args(int argc, char **argv, t_stack *a, t_stack *b)
{
	int	count;
	int	i;

	count = count_numbers(argc, argv);
	a->data = malloc(sizeof(int) * count);
	b->data = malloc(sizeof(int) * count);
	a->size = 0;
	b->size = 0;
	if (count == 0 || !a->data || !b->data)
		error_exit(a, b);
	i = 1;
	while (i < argc)
	{
		if (!parse_arg(argv[i], a))
			error_exit(a, b);
		i++;
	}
	if (has_duplicates(a))
		error_exit(a, b);
}
