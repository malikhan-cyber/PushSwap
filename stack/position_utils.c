/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   position_utils.c                                    :+:    :+:           */
/*                                                    +:+ +:+         +:+     */
/*   By: alkhan <alkhan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 10:08:18 by alkhan            #+#    #+#             */
/*   Updated: 2026/05/21 13:53:57 by kmurray        ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include <stdbool.h>
#include "list_utils.h"
#include "../operations/operations.h"

int	find_min_value(t_stack *stack)
{
	t_list	*node;
	int		min_value;

	node = stack->top;
	min_value = ((t_list_contents *)node->content)->value;
	while (node)
	{
		if (((t_list_contents *)node->content)->value < min_value)
			min_value = ((t_list_contents *)node->content)->value;
		node = node->next;
	}
	return (min_value);
}

int	find_min_position(t_stack *stack)
{
	t_list	*node;
	int		min_value;
	int		pos;

	min_value = find_min_value(stack);
	pos = 0;
	node = stack->top;
	while (node)
	{
		if (min_value == ((t_list_contents *)node->content)->value)
			return (pos);
		node = node->next;
		pos++;
	}
	return (-1);
}

int	find_max_value(t_stack *stack)
{
	t_list	*node;
	int		max_value;

	node = stack->top;
	max_value = ((t_list_contents *)node->content)->value;
	while (node)
	{
		if (((t_list_contents *)node->content)->value > max_value)
			max_value = ((t_list_contents *)node->content)->value;
		node = node->next;
	}
	return (max_value);
}

int	find_max_position(t_stack *stack)
{
	t_list	*node;
	int		max_value;
	int		pos;

	max_value = find_max_value(stack);
	pos = 0;
	node = stack->top;
	while (node)
	{
		if (max_value == ((t_list_contents *)node->content)->value)
			return (pos);
		node = node->next;
		pos++;
	}
	return (-1);
}

void	rotate(t_stacks *stacks, t_stack_name stack, int new_top_pos)
{
	int	size;

	size = ft_lstsize(get_stack(stacks, stack)->top);
	if (new_top_pos <= size / 2)
	{
		while (new_top_pos > 0)
		{
			opp_rot(stacks, stack);
			new_top_pos--;
		}
	}
	else
	{
		while (new_top_pos < size)
		{
			opp_rrot(stacks, stack);
			new_top_pos++;
		}
	}
}
