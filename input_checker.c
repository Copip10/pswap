/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   input_checker.c                                   :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: leode-fr <leode-fr@student.42nice.fr>     #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/24 12:03:12 by leode-fr         #+#    #+#              */
/*   Updated: 2026/11/30 14:44:11 by leode-fr        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_good_order(t_element *chain_a)
{
	while (chain_a != NULL && chain_a->next != NULL)
	{
		if (chain_a->i_number > chain_a->next->i_number)
			return (0);
		chain_a = chain_a->next;
	}
	return (1);
}

int	check_arg(char *argv)
{
	if (ft_strcmp(argv, "--simple") == 0 || ft_strcmp(argv, "--medium") == 0
		|| ft_strcmp(argv, "--complex") == 0
		|| ft_strcmp(argv, "--adaptive") == 0
		|| ft_strcmp(argv, "--bench") == 0)
		return (1);
	return (0);
}

int	which_arg(char **argv)
{
	int	i;
	int	func_complexity;
	int	bench;

	bench = 0;
	func_complexity = 0;
	i = 0;
	while (argv && argv[i])
	{
		if (ft_strstr(argv[i], "--simple") != NULL)
			func_complexity = 1;
		if (ft_strstr(argv[i], "--medium") != NULL)
			func_complexity = 2;
		if (ft_strstr(argv[i], "--complex") != NULL)
			func_complexity = 3;
		if (ft_strstr(argv[i], "--adaptive") != NULL)
			func_complexity = 4;
		if (ft_strstr(argv[i], "--bench") != NULL)
			bench = 10;
		i++;
	}
	return (func_complexity + bench);
}

int	read_arg(char **argv)
{
	int		i;
	int		func_complexity;
	int		bench_indicator;
	int		check_val;
	char	**str_mult_val;

	check_val = 0;
	bench_indicator = 0;
	func_complexity = 4;
	i = 1;
	while (argv[i])
	{
		str_mult_val = ft_split(argv[i], ' ');
		if (str_mult_val == NULL)
			return (-1);
		check_val = which_arg(str_mult_val);
		if (check_val >= 10)
			bench_indicator = 10;
		if (check_val != 0 && check_val != 10)
			func_complexity = check_val % 10;
		free_split(str_mult_val);
		i++;
	}
	return (bench_indicator + func_complexity);
}

int	clean(char **str)
{
	int	i;
	int	j;

	i = 0;
	if (str == NULL || str[i] == NULL)
		return (0);
	while (str[i])
	{
		j = 0;
		if (check_arg(str[i]) != 1)
		{
			if (str[i][j] == '-' || str[i][j] == '+')
				j++;
			if (str[i][j] == '\0')
				return (0);
			while (str[i][j])
			{
				if (str[i][j] < '0' || str[i][j] > '9')
					return (0);
				j++;
			}
		}
		i++;
	}
	return (1);
}
