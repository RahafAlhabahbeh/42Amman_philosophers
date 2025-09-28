/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ral-haba <ral-haba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 10:39:08 by ral-haba          #+#    #+#             */
/*   Updated: 2025/08/29 10:39:08 by ral-haba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	death_found(t_philo *philos)
{
	pthread_mutex_lock (philos->dead_lock);
	if (*philos->dead == 1)
	{
		pthread_mutex_unlock (philos->dead_lock);
		return (1);
	}
	pthread_mutex_unlock (philos->dead_lock);
	return (0);
}

int	is_all_eat(t_philo *philos)
{
	int	i;
	int	finish;

	i = 0;
	finish = 0;
	if (philos[0].num_times_to_eat == -42)
		return (0);
	while (i < philos[0].num_of_philos)
	{
		pthread_mutex_lock (philos[i].meal_lock);
		if (philos[i].meals_done >= philos[i].num_times_to_eat)
			finish++;
		pthread_mutex_unlock (philos[i].meal_lock);
		i++;
	}
	if (finish == philos[0].num_of_philos)
	{
		pthread_mutex_lock (philos[0].dead_lock);
		*philos->dead = 1;
		pthread_mutex_unlock (philos[0].dead_lock);
		return (1);
	}
	return (0);
}

static int	philo_dead(t_philo *philos, size_t time_to_die)
{
	pthread_mutex_lock (philos->meal_lock);
	if (ft_current_time () - philos->last_meal > time_to_die
		&&!(philos->num_times_to_eat >= 0
			&& philos->meals_done >= philos->num_times_to_eat))
	{
		pthread_mutex_unlock (philos->meal_lock);
		return (1);
	}
	pthread_mutex_unlock (philos->meal_lock);
	return (0);
}

int	is_dead(t_philo *philos)
{
	int	i;

	i = 0;
	while (!death_found(philos) && i < philos[0].num_of_philos)
	{
		if (philo_dead (&philos[i], philos[i].time_to_die))
		{
			pthread_mutex_lock (philos[0].dead_lock);
			*philos->dead = 1;
			pthread_mutex_unlock (philos[0].dead_lock);
			pthread_mutex_lock (philos->write_lock);
			printf("%zu %d %s\n",
				ft_current_time() - philos->start_time, philos->id, "die");
			pthread_mutex_unlock (philos->write_lock);
			return (1);
		}
		i++;
	}
	return (0);
}

void	*monitoring(void *philo_ptr)
{
	t_philo	*philos;

	philos = (t_philo *)philo_ptr;
	while (!death_found(philos))
	{
		if ((is_dead (philos) == 1 || is_all_eat (philos) == 1))
			break ;
		usleep(100);
	}
	return (philo_ptr);
}
