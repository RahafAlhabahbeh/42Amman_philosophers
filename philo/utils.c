/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ral-haba <ral-haba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 10:39:16 by ral-haba          #+#    #+#             */
/*   Updated: 2025/08/29 10:39:16 by ral-haba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_atoi(char *str)
{
	unsigned long long	nb;
	int					sign;
	int					i;

	nb = 0;
	sign = 1;
	i = 0;
	if (str)
	{
		while (str[i] == ' ' || str[i] == '\t' || str[i] == '\n'
			|| str[i] == '\v'
			|| str[i] == '\f' || str[i] == '\r')
			i++;
		if (str[i] == '-')
			sign = -1;
		if (str[i] == '-' || str[i] == '+')
			i++;
		while (str[i] >= '0' && str[i] <= '9')
		{
			nb = nb * 10 + (str[i] - '0');
			i++;
		}
	}
	return (sign * nb);
}

size_t	ft_current_time(void)
{
	size_t			t;
	struct timeval	time;
	int				daytime;

	daytime = gettimeofday (&time, NULL);
	if (daytime == -1)
		write_error ("\e[31m Error: \e[0m gettimeofday()");
	t = (time.tv_sec * 1000) + (time.tv_usec / 1000);
	return (t);
}

int	ft_strlen(char *str)
{
	int	len;

	len = 0;
	if (!str)
		return (0);
	while (str[len] != '\0')
		len++;
	return (len);
}

int	ft_usleep(size_t ms, t_philo *philo)
{
	size_t	start;

	start = ft_current_time();
	while (!death_found(philo) && (ft_current_time() - start) < ms)
		usleep(400);
	return (0);
}

void	print(char *str, t_philo *philo, int philo_id)
{
	size_t	time;

	if (death_found(philo))
		return ;
	pthread_mutex_lock(philo->write_lock);
	time = ft_current_time() - philo->start_time;
	if (death_found(philo))
	{
		pthread_mutex_unlock(philo->write_lock);
		return ;
	}
	printf("%zu %d %s\n", time, philo_id, str);
	pthread_mutex_unlock (philo->write_lock);
}
