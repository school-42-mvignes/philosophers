/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_and_time.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/14 22:39:46 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/18 22:15:55 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

long	get_time(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

bool	set_continue(t_data *data)
{
	bool	result;

	pthread_mutex_lock(&data->status_mutex);
	result = !data->stop_sumulation;
	pthread_mutex_unlock(&data->status_mutex);
	return (result);
}

void	*monitor_routine(void *arg)
{
	t_monitor	*monitor;
	t_data		*data;
	int			i;
	long		last_meal;

	monitor = (t_monitor *)arg;
	data = monitor->data;
	pthread_mutex_lock(&data->start_mutex);
	pthread_mutex_unlock(&data->start_mutex);
	while (set_continue(data))
	{
		i = monitor->min - 1;
		while (++i < monitor->max)
		{
			pthread_mutex_lock(&data->philos[i].meal_mutex);
			last_meal = data->philos[i].time_last_eat;
			pthread_mutex_unlock(&data->philos[i].meal_mutex);
			if (get_time() - last_meal >= data->time_to_die)
			{
				print_satus(data, &data->philos[i], IS_DEAD);
				return (NULL);
			}
		}
	}
	return (NULL);
}

void	curly_monitor(t_data *data)
{
	int		i;
	int		finished;

	finished = 0;
	i = 0;
	while (i < data->nb_philo)
	{
		pthread_mutex_lock(&data->philos[i].meal_mutex);
		if (data->philos[i].nb_meals >= data->nb_must_eat)
			finished++;
		pthread_mutex_unlock(&data->philos[i].meal_mutex);
		i++;
	}
	if (finished == data->nb_philo)
	{
		pthread_mutex_lock(&data->status_mutex);
		data->stop_sumulation = true;
		pthread_mutex_unlock(&data->status_mutex);
		return ;
	}
	ft_usleep(data, 1);
}

void	*monitor_all_eat(void *arg)
{
	t_data	*data;

	data = (t_data *)arg;
	pthread_mutex_lock(&data->start_mutex);
	pthread_mutex_unlock(&data->start_mutex);
	while (set_continue(data))
		curly_monitor(data);
	return (NULL);
}
