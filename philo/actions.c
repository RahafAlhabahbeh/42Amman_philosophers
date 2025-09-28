/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ral-haba <ral-haba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 10:37:44 by ral-haba          #+#    #+#             */
/*   Updated: 2025/08/29 10:37:44 by ral-haba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	start_eating(t_philo *philo)
{
	pthread_mutex_lock(philo->meal_lock);
	if (death_found(philo))
	{
		pthread_mutex_unlock(philo->meal_lock);
		return ;
	}
	print("is eating", philo, philo->id);
	philo->last_meal = ft_current_time();
	philo->meals_done++;
	pthread_mutex_unlock(philo->meal_lock);
	ft_usleep(philo->time_to_eat, philo);
}

void	unlock_fork(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
	}
	else
	{
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);
	}
}

void	eating(t_philo *philo)
{
	if (philo->num_of_philos == 1)
	{
		pthread_mutex_lock(philo->right_fork);
		print("has taken a fork", philo, philo->id);
		ft_usleep(philo->time_to_die, philo);
		pthread_mutex_unlock(philo->right_fork);
		return ;
	}
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->right_fork);
		print("has taken a fork1", philo, philo->id);
		pthread_mutex_lock(philo->left_fork);
		print("has taken a fork2", philo, philo->id);
	}
	else
	{
		pthread_mutex_lock(philo->left_fork);
		print("has taken a fork3", philo, philo->id);
		pthread_mutex_lock(philo->right_fork);
		print("has taken a fork4", philo, philo->id);
	}
	start_eating(philo);
	unlock_fork(philo);
}

void	sleeping(t_philo *philo)
{
	if (death_found(philo))
		return ;
	print("is sleeping", philo, philo->id);
	ft_usleep(philo->time_to_sleep, philo);
}

void	thinking(t_philo *philo)
{
	if (death_found(philo))
		return ;
	print("is thinking", philo, philo->id);
	ft_usleep(10, philo);
}
