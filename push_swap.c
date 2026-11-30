/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: antmacha <antmacha@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 13:56:00 by antmacha          #+#    #+#             */
/*   Updated: 2026/11/30 16:16:19 by antmacha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	start_resolve(t_element **chain_a, t_element **chain_b, int func_complex)
{
	double	disorder_nbr;
	int		adaptive;

	disorder_nbr = f_disorder(chain_a);
	adaptive = (func_complex % 10 == 4);
	if (adaptive)
		func_complex = check_func_complex(disorder_nbr, func_complex);
	if (is_good_order(*chain_a) != 1)
	{
		if (func_complex % 10 == 1)
			extrac_min(chain_a, chain_b);
		else if (func_complex % 10 == 2)
			chunk_based_sort(chain_a, chain_b);
		else
			com_start_complex(chain_a, chain_b);
	}
	if (func_complex >= 10)
		f_bench(disorder_nbr, func_complex, adaptive);
	return (1);
}

int	main(int argc, char **argv)
{
	int			i;
	int			func_complex;
	t_element	*lst_top_a;
	t_element	*lst_top_b;

	lst_top_a = NULL;
	lst_top_b = NULL;
	if (argc < 2)
		return (0);
	func_complex = read_arg(argv);
	if (func_complex == -1)
		return (write(2, "Error\n", 6), 1);
	i = split_and_fill(argv, &lst_top_a);
	if (i != 1)
	{
		free_list(&lst_top_a);
		write(2, "Error\n", 6);
		return (1);
	}
	start_resolve(&lst_top_a, &lst_top_b, func_complex);
	free_list(&lst_top_a);
	free_list(&lst_top_b);
	return (0);
}
