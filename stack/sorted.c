/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorted.c                                            :+:    :+:           */
/*                                                    +:+ +:+         +:+     */
/*   By: alkhan <alkhan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:45:53 by kmurray           #+#    #+#             */
/*   Updated: 2026/05/20 18:26:57 by kmurray        ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "stack.h"
#include "list_utils.h"

// checks in B
static bool	is_stack_sorted_b(t_stack *stacks)
{
	t_list	*node;

	node = stacks->top;
	if (!node)
		return (true);
	while (node->next)
	{
		if (!(get_content(node)->value > get_content(node->next)->value))
			return (false);
		node = node->next;
	}
	return (true);
}

// checks in `stack`
static bool	is_stack_sorted_a(t_stack *stack)
{
	t_list	*node;

	node = stack->top;
	if (!node)
		return (true);
	while (node->next)
	{
		if (!(get_content(node)->value < get_content(node->next)->value))
			return (false);
		node = node->next;
	}
	return (true);
}

bool	is_stack_sorted(t_stack *stack)
{
	if (stack->name == A)
		return (is_stack_sorted_a(stack));
	else
		return (is_stack_sorted_b(stack));
}
