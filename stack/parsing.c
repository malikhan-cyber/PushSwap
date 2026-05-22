/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   parsing.c                                           :+:    :+:           */
/*                                                      +:+                   */
/*   By: kmurray <kmurray@student.codam.nl>            +#+                    */
/*                                                    +#+                     */
/*   Created: 2026/04/20 14:12:09 by kmurray        #+#    #+#                */
/*   Updated: 2026/05/20 18:30:15 by kmurray        ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include <stdbool.h>
#include <stdlib.h>
#include "list_utils.h"
#define INT_UPPER_BOUNDS "2147483647"
#define INT_LOWER_BOUNDS "-2147483648"

static bool	is_within_limit(char *value)
{
	char	*limit;
	int		i;

	limit = INT_UPPER_BOUNDS;
	i = value[0] == '-';
	if (value[0] == '-')
		limit = INT_LOWER_BOUNDS;
	if (ft_strlen(value) < ft_strlen(limit))
		return (true);
	if (ft_strlen(value) > ft_strlen(limit))
		return (false);
	while (value[i])
	{
		if (value[i] < limit[i])
			return (true);
		if (value[i] > limit[i])
			return (false);
		i++;
	}
	return (true);
}

bool	is_integer(char *string)
{
	int	i;

	i = 0;
	if (string[i] == '-')
		i++;
	while (string[i])
	{
		if (!((string[i] >= '0') && (string[i] <= '9')))
			return (false);
		i++;
	}
	return (is_within_limit(string));
}

static bool	has_duplicates(t_stack *stack)
{
	t_list	*i;
	t_list	*j;

	i = stack->top;
	while (i)
	{
		j = i->next;
		while (j)
		{
			if (get_content(i)->value == get_content(j)->value)
				return (true);
			j = j->next;
		}
		i = i->next;
	}
	return (false);
}

// returns whether it was ok
// true for ok
// false for error
static bool	parse_argument(char **arguments, t_stack *stack)
{
	int				i;
	t_list_contents	*value;

	i = 0;
	while (arguments[i])
	{
		if (!is_integer(arguments[i]))
			return (false);
		value = malloc(sizeof(t_list_contents));
		if (!value)
			return (false);
		*value = new_contents(ft_atoi(arguments[i]), i);
		if (ft_lstadd_ell_back(&stack->top, value) == -1)
			return (false);
		i++;
	}
	return (true);
}

// parse the stack
// the first argument is the top of the stack
// the last will be the bottom
// so it keeps inserting at the end 
t_stack	parse_stack_a(int argc, char **argv)
{
	t_stack				stack;
	int					i;
	char				**arguments;

	i = 0;
	stack = new_stack(A);
	while (i < argc)
	{
		arguments = ft_split(argv[i], ' ');
		if (!parse_argument(arguments, &stack))
			return (stack_cleanup(stack));
		split_cleanup(arguments);
		i++;
	}
	if (has_duplicates(&stack))
		return (stack_cleanup(stack));
	stack.bottom = ft_lstlast(stack.top);
	return (stack);
}
