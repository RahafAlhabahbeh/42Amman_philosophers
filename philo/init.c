/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ral-haba <ral-haba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 10:39:00 by ral-haba          #+#    #+#             */
/*   Updated: 2025/08/29 10:39:00 by ral-haba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	forks_init(pthread_mutex_t *forks, int num_of_forks)
{
	int	i;

	i = 0;
	while (i < num_of_forks)
	{
		pthread_mutex_init (&forks[i], NULL);
		i++;
	}
}

void	args_init(t_philo *philo, char **argv)
{
	philo->num_of_philos = ft_atoi (argv[1]);
	philo->time_to_die = ft_atoi (argv[2]);
	philo->time_to_eat = ft_atoi (argv[3]);
	philo->time_to_sleep = ft_atoi (argv[4]);
	if (argv[5])
		philo->num_times_to_eat = ft_atoi (argv[5]);
	else
		philo->num_times_to_eat = -42;
}

void	philos_init(t_philo *philo, t_data *data,
		pthread_mutex_t *forks, char **argv)
{
	int	i;

	i = 0;
	while (i < ft_atoi(argv[1]))
	{
		philo[i].id = i + 1;
		philo[i].eating = 0;
		philo[i].meals_done = 0;
		args_init (&philo[i], argv);
		philo[i].start_time = ft_current_time ();
		philo[i].last_meal = ft_current_time ();
		philo[i].write_lock = &data->write_lock;
		philo[i].dead_lock = &data->dead_lock;
		philo[i].meal_lock = &data->meal_lock;
		philo[i].dead = &data->dead_flag;
		philo[i].left_fork = &forks[i];
		if (i == 0)
			philo[i].right_fork = &forks[philo[i].num_of_philos - 1];
		else
			philo[i].right_fork = &forks[i - 1];
		i++;
	}
}

void	data_init(t_data *data, t_philo *philos)
{
	data->dead_flag = 0;
	data->philos = philos;
	pthread_mutex_init (&data->write_lock, NULL);
	pthread_mutex_init (&data->dead_lock, NULL);
	pthread_mutex_init (&data->meal_lock, NULL);
}
