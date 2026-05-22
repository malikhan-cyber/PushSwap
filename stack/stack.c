/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   stack.c                                             :+:    :+:           */
/*                                                      +:+                   */
/*   By: kmurray <kmurray@student.codam.nl>            +#+                    */
/*                                                    +#+                     */
/*   Created: 2026/04/14 12:55:34 by kmurray        #+#    #+#                */
/*   Updated: 2026/05/20 18:30:34 by kmurray        ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "../sorting.h"
#include "flags.h"
#include "parsing.h"

// returns a new stack because this is usually used for parsing erros
// (this doesnt allocate anything)
t_stack	stack_cleanup(t_stack stack)
{
	ft_lstclear(&stack.top, free);
	return (new_stack(stack.name));
}

t_stack	new_stack(t_stack_name name)
{
	t_stack	stack;

	stack.name = name;
	stack.top = NULL;
	stack.bottom = NULL;
	return (stack);
}

static t_sorting_info	new_info(void)
{
	t_sorting_info	info;

	info.alg = NOT_SET;
	info.show_bench = false;
	info.init_disorder = 0.0;
	info.sorting_strategy = NULL;
	info.operations = 0;
	info.sa = 0;
	info.sb = 0;
	info.ss = 0;
	info.pa = 0;
	info.pb = 0;
	info.ra = 0;
	info.rb = 0;
	info.rr = 0;
	info.rra = 0;
	info.rrb = 0;
	info.rrr = 0;
	return (info);
}

t_stacks	setup_stacks(int argc, char **argv)
{
	t_stacks	stacks;
	int			flags;

	stacks.info = new_info();
	flags = parse_flags(argc, argv, &stacks.info);
	if (flags == -1)
	{
		stacks.a.top = NULL;
		return (stacks);
	}
	stacks.a = parse_stack_a(argc - 1 - flags, argv + 1 + flags);
	stacks.info.init_disorder = complexity(stacks.a);
	if (stacks.a.top)
		stacks.b = new_stack(B);
	return (stacks);
}
