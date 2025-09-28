/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ral-haba <ral-haba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 10:37:54 by ral-haba          #+#    #+#             */
/*   Updated: 2025/08/30 16:41:32 by ral-haba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*philo_routine(void *philo_ptr)
{
	t_philo	*philo;

	philo = (t_philo *)philo_ptr;
	if (philo->id % 2 == 0)
		usleep(100);
	while (!death_found(philo))
	{
		if (death_found(philo))
			return (NULL);
		eating(philo);
		pthread_mutex_lock (philo->meal_lock);
		if (death_found(philo) && (philo->num_times_to_eat > 0
				&& philo->meals_done >= philo->num_times_to_eat))
		{
			pthread_mutex_unlock (philo->meal_lock);
			return (philo_ptr);
		}
		pthread_mutex_unlock (philo->meal_lock);
		sleeping(philo);
		thinking(philo);
		usleep(50);
	}
	return (philo_ptr);
}

int	thread_create(t_data *data, pthread_mutex_t *forks)
{
	pthread_t	observer_thread;
	int			i;

	if (pthread_create(&observer_thread, NULL,
			&monitoring, data->philos) != 0)
		cleanup("\e[31m Thread creation error \e[0m", data, forks);
	i = 0;
	while (i < data->philos[0].num_of_philos)
	{
		if (pthread_create(&data->philos[i].thread,
				NULL, philo_routine, &data->philos[i]) != 0)
			cleanup("\e[31m Thread creation error \e[0m", data, forks);
		i++;
	}
	i = 0;
	if (pthread_join(observer_thread, NULL) != 0)
		cleanup("\e[31m Thread joining error \e[0m", data, forks);
	while (i < data->philos[0].num_of_philos)
	{
		if (pthread_join(data->philos[i].thread, NULL) != 0)
			cleanup("\e[31m Thread joining error \e[0m", data, forks);
		i++;
	}
	return (0);
}
