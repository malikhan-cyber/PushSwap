/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   parsing.h                                           :+:    :+:           */
/*                                                      +:+                   */
/*   By: kmurray <kmurray@student.codam.nl>            +#+                    */
/*                                                    +#+                     */
/*   Created: 2026/04/20 14:20:41 by kmurray        #+#    #+#                */
/*   Updated: 2026/05/16 18:07:10 by kmurray        ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H
# include "stack.h"

t_stack	parse_stack_a(int argc, char **argv);
bool	is_integer(char *string);
#endif
