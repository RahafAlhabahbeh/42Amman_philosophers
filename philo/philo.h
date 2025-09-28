/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ral-haba <ral-haba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 10:55:00 by ral-haba          #+#    #+#             */
/*   Updated: 2025/08/29 10:55:00 by ral-haba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <pthread.h>
# include <unistd.h>
# include <stdlib.h>
# include <sys/time.h>

# define PHILO_MAX 200

typedef struct s_philo
{
	pthread_mutex_t	*dead_lock;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	pthread_mutex_t	*meal_lock;
	pthread_mutex_t	*write_lock;
	pthread_t		thread;
	int				id;
	int				eating;
	int				meals_done;
	int				num_of_philos;
	int				num_times_to_eat;
	int				*dead;
	size_t			start_time;
	size_t			last_meal;
	size_t			time_to_sleep;
	size_t			time_to_eat;
	size_t			time_to_die;
}	t_philo;

typedef struct s_data
{
	pthread_mutex_t	write_lock;
	pthread_mutex_t	dead_lock;
	pthread_mutex_t	meal_lock;
	t_philo			*philos;
	int				dead_flag;
}	t_data;

void	data_init(t_data *data, t_philo *philos);
void	forks_init(pthread_mutex_t *forks, int num_of_forks);
void	philos_init(t_philo *philo, t_data *data,
			pthread_mutex_t *forks, char **argv);
void	args_init(t_philo *philo, char **argv);
void	cleanup(char *str, t_data *data, pthread_mutex_t *forks);

void	eating(t_philo *philo);
void	sleeping(t_philo *philo);
void	thinking(t_philo *philo);
void	*philo_routine(void *philo_ptr);
void	*monitoring(void *philos);
void	print(char *str, t_philo *philo, int philo_id);
void	write_error(char *str);

int		ft_atoi(char *str);
int		thread_create(t_data *data, pthread_mutex_t *forks);
int		ft_strlen(char *str);
int		check_args1(char **argv);
int		check_args2(char **argv);
int		ft_usleep(size_t ms, t_philo *philo);
int		death_found(t_philo *philos);
int		is_dead(t_philo *philos);
int		is_all_eat(t_philo *philos);

size_t	ft_current_time(void);

#endif
