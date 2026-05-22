/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   insertion_sort.c                                    :+:    :+:           */
/*                                                    +:+ +:+         +:+     */
/*   By: alkhan <alkhan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 17:49:26 by alkhan            #+#    #+#             */
/*   Updated: 2026/05/21 13:49:18 by kmurray        ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "../operations/operations.h"
#include "../stack/list_utils.h"
#include "../stack/position_utils.h"
#include "../stack/sorted.h"
#include "insertion.h"
#include <stdbool.h>

// This function is going to set up stack B, before insertion starts,
// add 3 numbers from stack a, and sort them.
static int	set_stack_b(t_stacks *stacks)
{
	while (ft_lstsize(stacks->b.top) < 3)
		opp_push(stacks, B);
	if (is_stack_sorted(&stacks->b))
		return (1);
	if (get(&stacks->b, 0)->value > get(&stacks->b, 2)->value && get(&stacks->b,
			2)->value > get(&stacks->b, 1)->value)
		return (opp_rrot(stacks, B), opp_swap(stacks, B), 1);
	else if (get(&stacks->b, 1)->value > get(&stacks->b, 0)->value
		&& get(&stacks->b, 0)->value > get(&stacks->b, 2)->value)
		return (opp_swap(stacks, B), 1);
	else if (get(&stacks->b, 2)->value > get(&stacks->b, 0)->value
		&& get(&stacks->b, 0)->value > get(&stacks->b, 1)->value)
		return (opp_rrot(stacks, B), 1);
	else if (get(&stacks->b, 1)->value > get(&stacks->b, 2)->value
		&& get(&stacks->b, 2)->value > get(&stacks->b, 0)->value)
		return (opp_rot(stacks, B), 1);
	else if (get(&stacks->b, 2)->value > get(&stacks->b, 1)->value
		&& get(&stacks->b, 1)->value > get(&stacks->b, 0)->value)
		return (opp_swap(stacks, B), opp_rot(stacks, B), 1);
	return (-1);
}

void	insertion_sort(t_stacks *stacks)
{
	int	insert_position;
	int	size;

	if (set_stack_b(stacks) != 1)
		return ;
	while (stacks->a.top)
	{
		insert_position = find_insert_pos(&stacks->b,
				get_content(stacks->a.top)->value);
		rotate(stacks, B, insert_position);
		opp_push(stacks, B);
	}
	insert_position = find_max_position(&stacks->b);
	rotate(stacks, B, insert_position);
	size = ft_lstsize(stacks->b.top);
	while (size > 0)
	{
		opp_push(stacks, A);
		size--;
	}
}
