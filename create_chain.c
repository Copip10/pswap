/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_chain.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: antmacha <antmacha@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 15:47:05 by antmacha          #+#    #+#             */
/*   Updated: 2026/11/30 16:01:16 by antmacha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	check_double(t_element **chain)
{
	t_element	*current;
	t_element	*previus;

	current = *chain;
	while (current)
	{
		previus = current->next;
		while (previus)
		{
			if (previus->i_number == current->i_number)
				return (0);
			previus = previus->next;
		}
		current = current->next;
	}
	return (1);
}

int	f_add_node(t_element **chain, t_element **node)
{
	t_element	*iterate;

	iterate = (*chain);
	while (iterate->next != NULL)
		iterate = iterate->next;
	iterate->next = (*node);
	return (1);
}

int	start_fill(long number, t_element **chain,
		int (*func)(t_element **, t_element **))
{
	t_element	*tmp;

	tmp = f_start_node(number, 1);
	if (tmp == NULL)
		return (0);
	if (*chain == NULL)
		*chain = tmp;
	else
		func(chain, &tmp);
	return (1);
}

int	check_start_fill(char **str_mult_val, t_element **chain, int i)
{
	if (check_arg(str_mult_val[i]) == 0)
	{
		if (start_fill(ft_atoi(str_mult_val[i]), chain, f_add_node) == 0)
		{
			free_split(str_mult_val);
			return (0);
		}
	}
	return (1);
}

int	split_and_fill(char **av, t_element **chain)
{
	int		j;
	int		i;
	char	**str_mult_val;

	i = 0;
	j = 1;
	while (av[j])
	{
		i = 0;
		str_mult_val = ft_split(av[j], ' ');
		if (clean(str_mult_val) != 1 || is_it_int(str_mult_val) != 1)
			return (free_split(str_mult_val), 0);
		while (str_mult_val[i])
		{
			if (check_start_fill(str_mult_val, chain, i) == 0)
				return (0);
			i++;
		}
		j++;
		free_split(str_mult_val);
	}
	if (check_double(chain) != 1)
		return (0);
	return (1);
}
