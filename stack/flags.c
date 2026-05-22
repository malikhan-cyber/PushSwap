/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   flags.c                                             :+:    :+:           */
/*                                                      +:+                   */
/*   By: kmurray <kmurray@student.codam.nl>            +#+                    */
/*                                                    +#+                     */
/*   Created: 2026/05/18 13:59:50 by kmurray        #+#    #+#                */
/*   Updated: 2026/05/18 18:22:22 by kmurray        ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include "stack.h"

// returns 1 if it was ok
// and -1 if it wasnt (flag already set)
static int	set_algorithm(t_sorting_info *info, t_strategy new_strategy)
{
	if (info->alg != NOT_SET)
		return (-1);
	info->alg = new_strategy;
	return (1);
}

// returns -1 on error (invalid flag)
// returns 0 on should break
// returns 1 on ok flag
static int	handle_flag(t_sorting_info *info, char *flag)
{
	if (ft_strncmp(flag, "--simple", 9) == 0)
		return (set_algorithm(info, SIMPLE));
	else if (ft_strncmp(flag, "--medium", 9) == 0)
		return (set_algorithm(info, MEDIUM));
	else if (ft_strncmp(flag, "--complex", 10) == 0)
		return (set_algorithm(info, COMPLEX));
	else if (ft_strncmp(flag, "--adaptive", 11) == 0)
		return (set_algorithm(info, ADAPTIVE));
	else if (ft_strncmp(flag, "--bench", 8) == 0)
	{
		if (info->show_bench)
			return (-1);
		info->show_bench = true;
		return (1);
	}
	else
		return (0);
}

// returns the start of the integers
// or -1 on error
int	parse_flags(int argc, char **argv, t_sorting_info *info)
{
	int	i;
	int	flag_status;

	i = 1;
	while (i < argc)
	{
		flag_status = handle_flag(info, argv[i]);
		if (flag_status == -1)
			return (-1);
		if (flag_status == 0)
			break ;
		i++;
	}
	if (info->alg == NOT_SET)
		info->alg = ADAPTIVE;
	return (i - 1);
}
