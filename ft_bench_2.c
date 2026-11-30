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
		ft_putstr(" : ", 2);
		ft_putnbr(operation_amount()[i], 2);
		write(2, " ", 1);
		i++;
	}
	write(2, "\n", 1);
}

void	print_ops(void)
{
	print_range(0, 11 / 2);
	print_range(11 / 2, 11);
}
