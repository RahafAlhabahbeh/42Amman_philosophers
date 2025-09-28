/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ral-haba <ral-haba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 10:38:45 by ral-haba          #+#    #+#             */
/*   Updated: 2025/08/29 10:38:45 by ral-haba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	input_content(char *str)
{
	int	i;

	i = 0;
	if (str)
	{
		while (str[i])
		{
			if (str[i] > '9' || str[i] < '0')
				return (0);
			i++;
		}
	}
	return (1);
}

int	check_args1(char **argv)
{
	if (input_content(argv[1]) == 0
		|| ft_atoi(argv[1]) <= 0
		|| ft_atoi(argv[1]) > PHILO_MAX)
	{
		write_error("\e[31m invalid philos number \e[0m");
		return (1);
	}
	if (input_content(argv[2]) == 0
		|| ft_strlen(argv[2]) > 10)
	{
		write_error("\e[31m invalid time to die \e[0m");
		return (1);
	}
	if (input_content(argv[3]) == 0
		|| ft_strlen(argv[3]) > 10)
	{
		write_error("\e[31m invalid time to eat \e[0m");
		return (1);
	}
	if (check_args2(argv) == 1)
		return (1);
	return (0);
}

int	check_args2(char **argv)
{
	if (input_content(argv[4]) == 0
		|| ft_strlen(argv[4]) > 10)
	{
		write_error("\e[31m invalid time to sleep \e[0m");
		return (1);
	}
	if (argv[5] && (input_content(argv[5]) == 0
			|| ft_atoi(argv[5]) <= 0
			|| ft_strlen(argv[5]) > 10))
	{
		write_error("\e[31m invalid num of times each philo should eat \e[0m");
		return (1);
	}
	return (0);
}
