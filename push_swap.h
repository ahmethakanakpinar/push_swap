/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aakpinar <aakpinar@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 11:41:25 by aakpinar          #+#    #+#             */
/*   Updated: 2026/12/24 00:27:46 by aakpinar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>

typedef struct s_stack
{
	int	*data;
	int	size;
}	t_stack;

/* parse.c */
void	parse_args(int argc, char **argv, t_stack *a, t_stack *b);

/* utils.c */
void	put_line(int fd, char *str);
int		str_equal(char *s1, char *s2);
int		is_sorted(t_stack *s);
void	free_stacks(t_stack *a, t_stack *b);
void	error_exit(t_stack *a, t_stack *b);

/* operations.c */
void	apply_op(t_stack *a, t_stack *b, char *op);

/* moves.c */
void	do_op(t_stack *a, t_stack *b, char *op);
int		index_of(t_stack *s, int value);
void	rotate_to_top(t_stack *a, t_stack *b, char name, int value);

/* sort.c */
void	sort_small(t_stack *a, t_stack *b);
void	sort_big(t_stack *a, t_stack *b);

#endif
