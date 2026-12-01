/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   ft_bench_2.c                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: leode-fr <leode-fr@student.42nice.fr>     #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/28 17:30:00 by leode-fr         #+#    #+#              */
/*   Updated: 2026/11/30 14:44:05 by leode-fr        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_range(int i, int end)
{
	static char	*names[11] = {"sa", "sb", "ss", "pa", "pb", "ra",
		"rb", "rr", "rra", "rrb", "rrr"};

	write(2, "[bench] ", 8);
	while (i < end)
	{
		ft_putstr(names[i], 2);
		ft_putstr(": ", 2);
		ft_putnbr(operation_amount()[i], 2);
		write(2, " ", 1);
		i++;
	}
	write(2, "\n", 1);
}

void	print_strategy(int func_complex, int adaptive)
{
	if (adaptive)
		ft_putstr("Adaptive / ", 2);
	else if (func_complex % 10 == 1)
		ft_putstr("Simple / ", 2);
	else if (func_complex % 10 == 2)
		ft_putstr("Medium / ", 2);
	else
		ft_putstr("Complex / ", 2);
	if (func_complex % 10 == 1)
		ft_putstr("O(n^2)", 2);
	else if (func_complex % 10 == 2)
		ft_putstr("O(n*sqrt(n))", 2);
	else
		ft_putstr("O(n log n)", 2);
}

void	print_ops(void)
{
	print_range(0, 11 / 2);
	print_range(11 / 2, 11);
}

void	print_op(char *op)
{
	ft_putstr(op, 1);
}
