/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorting.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alkhan <alkhan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/13 14:26:02 by kmurray           #+#    #+#             */
/*   Updated: 2026/05/20 17:52:01 by alkhan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SORTING_H
# define SORTING_H
# include "simple/sort_small_list.h"
# include "operations/operations.h"

// starts the simple sorting algorithm
// todo: the actual algorithm is not here
int		simple_sorting(t_stacks *stacks);
void	insertion_sort(t_stacks *stacks);
void	selection_sort(t_stacks *stacks);
void	slow_sort(t_stacks *stacks);

// starts the medium sorting algorithm
// todo: the actual algorithm is not here
int		medium_sorting(t_stacks *stacks);

// starts the complex sorting algorithm
// todo: the actual algorithm is not here
int		complex_sorting(t_stacks *stacks);

// starts the adaptive sorting algorithm
// todo: the actual algorithm is not here
int		adaptive_sorting(t_stacks *stacks);
#endif
