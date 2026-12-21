/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 11:42:31 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/21 11:42:31 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <limits.h>
#include "push_swap.h"

/* Counts the numbers in all arguments. Numbers are separated by spaces. */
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

/* Converts str to an int: an optional sign, then at least one digit and
** nothing else, within the int range. Returns 0 if str is not like that. */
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
	if (*str == '\0')
		return (0);
	while (*str)
	{
		if (!ft_isdigit(*str))
			return (0);
		result = result * 10 + (*str - '0');
		if (result * sign > INT_MAX || result * sign < INT_MIN)
			return (0);
		str++;
	}
	*out = (int)(result * sign);
	return (1);
}

static void	free_words(char **words)
{
	int	i;

	i = 0;
	while (words[i])
	{
		free(words[i]);
		i++;
	}
	free(words);
}

/* Adds the numbers of one argument to a. An argument may hold several
** numbers ("3 2 1"). Returns 0 if one of them is invalid or there is none. */
static int	parse_arg(char *arg, t_stack *a)
{
	char	**words;
	int		ok;
	int		i;

	words = ft_split(arg, ' ');
	if (!words)
		return (0);
	ok = (words[0] != NULL);
	i = 0;
	while (ok && words[i])
	{
		ok = parse_int(words[i], &a->data[a->size]);
		a->size++;
		i++;
	}
	free_words(words);
	return (ok);
}

/* Fills a with the arguments, the first one on top, and gives b the same
** capacity. On any invalid input it prints "Error" and exits. */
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
