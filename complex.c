/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   complex.c                                         :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: leode-fr <leode-fr@student.42nice.fr>     #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/26 14:39:30 by leode-fr         #+#    #+#              */
/*   Updated: 2026/11/30 14:43:59 by leode-fr        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	com_fill_index(t_element **chain)
{
	t_element	*iterate;
	int			to_stock;
	t_element	*curr;

	iterate = *chain;
	curr = iterate;
	while (curr)
	{
		to_stock = 0;
		iterate = *chain;
		while (iterate)
		{
			if (curr->i_number > iterate->i_number)
				to_stock += 1;
			iterate = iterate->next;
		}
		curr->index = to_stock;
		curr = curr->next;
	}
}

int	com_get_bit(int index, int bit)
{
	return ((index >> bit) & 1);
}

void	com_sort(t_element **a, t_element **b, int size, int bit)
{
	int	count;

	count = 0;
	while (count < size)
	{
		if (com_get_bit((*a)->index, bit) == 0)
			pb(a, b);
		else
			ra(a, 1);
		count++;
	}
	while (*b)
		pa(a, b);
}

int	com_maxbits(int size)
{
	int	i;

	i = 0;
	while (size > 0)
	{
		size = size >> 1;
		i++;
	}
	return (i);
}

void	com_start_complex(t_element **chain_a, t_element **chain_b)
{
	int	size;
	int	max_bits;
	int	bit;

	size = lst_size(*chain_a);
	max_bits = com_maxbits(size - 1);
	com_fill_index(chain_a);
	bit = 0;
	while (bit < max_bits)
	{
		com_sort(chain_a, chain_b, size, bit);
		bit++;
	}
}
