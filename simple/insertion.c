/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   insertion.c                                         :+:    :+:           */
/*                                                    +:+ +:+         +:+     */
/*   By: alkhan <alkhan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 17:50:44 by kmurray           #+#    #+#             */
/*   Updated: 2026/05/20 18:22:41 by kmurray        ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "../stack/list_utils.h"
#include "../stack/position_utils.h"
#include <stdbool.h>

static int	find_insert_pos_b(t_stack *stack, int value)
{
	int		counter;
	t_list	*node;

	counter = 0;
	node = stack->top;
	if (value > find_max_value(stack))
		return (find_max_position(stack));
	if (value < find_min_value(stack))
	{
		if (find_min_position(stack) == ft_lstsize(stack->top))
			return (ft_lstsize(stack->top));
		return (find_min_position(stack) + 1);
	}
	while (counter != ft_lstsize(stack->top))
	{
		if (node->next && ((value < get_content(node)->value)
				&& (value > get_content(node->next)->value)))
			return (counter + 1);
		node = node->next;
		counter++;
	}
	return (counter);
}

static int	find_insert_pos_a(t_stack *stack, int value)
{
	int		counter;
	t_list	*node;

	counter = 0;
	node = stack->top;
	if (value > find_max_value(stack))
		return (find_max_position(stack) + 1);
	if (value < find_min_value(stack))
		return (find_min_position(stack));
	while (counter != ft_lstsize(stack->top))
	{
		if (node->next && ((value > get_content(node)->value)
				&& (value < get_n(node, 1)->value)))
			return (counter + 1);
		node = node->next;
		counter++;
	}
	return (counter);
}

int	find_insert_pos(t_stack *stack, int value)
{
	if (stack->name == A)
		return (find_insert_pos_a(stack, value));
	else
		return (find_insert_pos_b(stack, value));
}
