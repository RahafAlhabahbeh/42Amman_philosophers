/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ral-haba <ral-haba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 10:39:04 by ral-haba          #+#    #+#             */
/*   Updated: 2025/08/29 10:39:04 by ral-haba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_data			data;
	pthread_mutex_t	forks[PHILO_MAX];
	t_philo			philos[PHILO_MAX];

	if (argc == 5 || argc == 6)
	{
		if (check_args1(argv) == 0)
		{
			data_init (&data, philos);
			forks_init (forks, ft_atoi(argv[1]));
			philos_init (philos, &data, forks, argv);
			thread_create (&data, forks);
			cleanup(NULL, &data, forks);
		}
	}
	else
		write_error ("\e[31mShould be 4 or 5 arguments\e[0m");
	return (0);
}
