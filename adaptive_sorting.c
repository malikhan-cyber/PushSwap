/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive_sorting.c                                  :+:    :+:           */
/*                                                    +:+ +:+         +:+     */
/*   By: alkhan <alkhan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/13 18:29:31 by kmurray           #+#    #+#             */
/*   Updated: 2026/05/21 13:22:22 by kmurray        ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "operations/operations.h"
#include "sorting.h"
#include "stack/list_utils.h"

static void	set_algorithm_name(char **name, int disorder, int len)
{
	if (len == 2 || len == 3 || len == 5)
		*name = "Adaptive (Small sort) / O(~n)";
	else if (len <= 10)
		*name = "Adaptive (insertion) / O(n²)";
	else if (disorder < 0.2 && len <= 100)
		*name = "Adaptive (SlowSort) / O(n²)";
	else if (disorder < 0.2)
		*name = "Adaptive (Insertion) / O(n)";
	else if (disorder < 0.5)
		*name = "Adaptive (block inspired) / O(n√n̅)";
	else
		*name = "Adaptive (radix) / (n log(n))";
}

int	adaptive_sorting(t_stacks *stacks)
{
	float	disorder;
	int		len;

	disorder = complexity(stacks->a);
	len = ft_lstsize(stacks->a.top);
	set_algorithm_name(&stacks->info.sorting_strategy, disorder, len);
	if (len == 2 || len == 3 || len == 5)
		sort_small_stacks(stacks);
	else if (len == 4)
		insertion_sort(stacks);
	else if (len <= 10)
		selection_sort(stacks);
	else if (disorder < 0.2 && len <= 100)
		slow_sort(stacks);
	else if (disorder < 0.2)
		insertion_sort(stacks);
	else if (disorder < 0.5)
		medium_sorting(stacks);
	else
		complex_sorting(stacks);
	return (0);
}
