/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small_list.c                                   :+:    :+:           */
/*                                                    +:+ +:+         +:+     */
/*   By: alkhan <alkhan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/20 11:24:43 by alkhan            #+#    #+#             */
/*   Updated: 2026/05/21 13:55:27 by kmurray        ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "../operations/operations.h"
#include "../simple/insertion.h"
#include "../simple/sort_small_list.h"
#include "../stack/list_utils.h"
#include "../stack/position_utils.h"
#include "../stack/sorted.h"
#include <stdbool.h>

static int	three_numbers_sort(t_stacks *stacks)
{
	if (is_stack_sorted(&stacks->a))
		return (1);
	if (get(&stacks->a, 0)->value > get(&stacks->a, 1)->value && get(&stacks->a,
			1)->value > get(&stacks->a, 2)->value)
		return (opp_rot(stacks, A), opp_swap(stacks, A), 1);
	else if (get(&stacks->a, 0)->value > get(&stacks->a, 2)->value
		&& get(&stacks->a, 2)->value > get(&stacks->a, 1)->value)
		return (opp_rot(stacks, A), 1);
	else if (get(&stacks->a, 1)->value > get(&stacks->a, 2)->value
		&& get(&stacks->a, 2)->value > get(&stacks->a, 0)->value)
		return (opp_rrot(stacks, A), opp_swap(stacks, A), 1);
	else if (get(&stacks->a, 2)->value > get(&stacks->a, 0)->value
		&& get(&stacks->a, 0)->value > get(&stacks->a, 1)->value)
		return (opp_swap(stacks, A), 1);
	else if (get(&stacks->a, 1)->value > get(&stacks->a, 0)->value
		&& get(&stacks->a, 0)->value > get(&stacks->a, 2)->value)
		return (opp_rrot(stacks, A), 1);
	return (-1);
}

static int	two_numbers_sort(t_stacks *stacks)
{
	if (is_stack_sorted(&stacks->a))
		return (1);
	else
		return (opp_swap(stacks, A), 1);
	return (-1);
}

static int	five_number_sort(t_stacks *stacks)
{
	int	insert_position;

	if (is_stack_sorted(&stacks->a))
		return (1);
	while (ft_lstsize(stacks->b.top) != 3)
		opp_push(stacks, B);
	if (!is_stack_sorted(&stacks->a))
		three_numbers_sort(stacks);
	if (get(&stacks->b, 0)->value < get(&stacks->b, 1)->value)
		opp_swap(stacks, B);
	while (stacks->b.top)
	{
		insert_position = find_insert_pos(&stacks->a,
				get_content(stacks->b.top)->value);
		rotate(stacks, A, insert_position);
		opp_push(stacks, A);
	}
	rotate(stacks, A, find_max_position(&stacks->a) + 1);
	return (1);
}

void	sort_small_stacks(t_stacks *stacks)
{
	if (ft_lstsize(stacks->a.top) == 3)
		three_numbers_sort(stacks);
	else if (ft_lstsize(stacks->a.top) == 2)
		two_numbers_sort(stacks);
	else if (ft_lstsize(stacks->a.top) == 5)
		five_number_sort(stacks);
}
