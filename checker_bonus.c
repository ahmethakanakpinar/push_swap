/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 14:24:57 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/24 14:24:57 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Returns 1 if line is exactly one of the 11 instructions, 0 otherwise. */
static int	is_valid_op(char *line)
{
	return (str_equal(line, "sa") || str_equal(line, "sb")
		|| str_equal(line, "ss") || str_equal(line, "pa")
		|| str_equal(line, "pb") || str_equal(line, "ra")
		|| str_equal(line, "rb") || str_equal(line, "rr")
		|| str_equal(line, "rra") || str_equal(line, "rrb")
		|| str_equal(line, "rrr"));
}

/* Reads the standard input one character at a time and runs each line as
** an instruction. A line must be exactly an instruction followed by '\n':
** an unknown name, spaces, an empty line or a last line without '\n' is an
** error. No instruction is longer than 3 characters, so line has room for
** 3 characters and the '\0'. */
static void	read_instructions(t_stack *a, t_stack *b)
{
	char	line[4];
	char	c;
	int		len;

	len = 0;
	while (read(0, &c, 1) == 1)
	{
		if (c == '\n')
		{
			line[len] = '\0';
			if (!is_valid_op(line))
				error_exit(a, b);
			apply_op(a, b, line);
			len = 0;
		}
		else if (len == 3)
			error_exit(a, b);
		else
		{
			line[len] = c;
			len++;
		}
	}
	if (len != 0)
		error_exit(a, b);
}

int	main(int argc, char **argv)
{
	t_stack	a;
	t_stack	b;

	if (argc < 2)
		return (0);
	parse_args(argc, argv, &a, &b);
	read_instructions(&a, &b);
	if (is_sorted(&a) && b.size == 0)
		put_line(1, "OK");
	else
		put_line(1, "KO");
	free_stacks(&a, &b);
	return (0);
}
