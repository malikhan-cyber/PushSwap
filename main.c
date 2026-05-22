/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alkhan <alkhan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/13 12:07:17 by kmurray           #+#    #+#             */
/*   Updated: 2026/05/22 17:41:11 by alkhan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdbool.h>
#include "sorting.h"
#include "stack/parsing.h"
#include "stack/stack.h"
#include "stack/position_utils.h"
#include "stack/sorted.h"

static void	print_bench_info(t_stacks stacks)
{
	ft_fprintf(2, "[bench] disorder: %.2f%%\n",
		(double)stacks.info.init_disorder * 100.0);
	ft_fprintf(2, "[bench] strategy: %s\n", stacks.info.sorting_strategy);
	ft_fprintf(2, "[bench] total_ops: %i\n", stacks.info.operations);
	ft_fprintf(2, "[bench] sa: %i, sb: %i, ss: %i, pa: %i, pb: %i\n",
		stacks.info.sa, stacks.info.sb, stacks.info.ss,
		stacks.info.pa, stacks.info.pb);
	ft_fprintf(2, "[bench] ra: %i, rb: %i, rr: %i, rra: %i, rrb: %i, rrr: %i\n",
		stacks.info.ra, stacks.info.rb, stacks.info.rr,
		stacks.info.rra, stacks.info.rrb, stacks.info.rrr);
}

static int	sort(t_stacks *stacks)
{
	if (stacks->info.alg == SIMPLE)
		return (simple_sorting(stacks));
	else if (stacks->info.alg == MEDIUM)
		return (medium_sorting(stacks));
	else if (stacks->info.alg == COMPLEX)
		return (complex_sorting(stacks));
	else if (stacks->info.alg == ADAPTIVE)
		return (adaptive_sorting(stacks));
	else
		return (adaptive_sorting(stacks));
}

int	main(int argc, char **argv)
{
	t_stacks	stacks;

	if (argc <= 1)
		return (0);
	stacks = setup_stacks(argc, argv);
	if (!stacks.a.top)
		return (ft_fprintf(2, "Error\n"), 1);
	if (!is_stack_sorted(&stacks.a))
	{
		if (sort(&stacks) == 1)
			return (ft_fprintf(2, "Error\n"), 1);
	}
	if (stacks.info.show_bench)
		print_bench_info(stacks);
	stack_cleanup(stacks.a);
	stack_cleanup(stacks.b);
	return (0);
}
// a and b are pointers to the base of the stack
// each node in the list contains a value
// sort them by switching the nodes
