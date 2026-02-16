/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_and_time.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/14 22:39:46 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/16 21:26:14 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_time(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

void	check_all_eat(t_data *data)
{
	int	i;
	int	finished;
	int	meals;

	if (data->nb_must_eat == -1)
		return ;
	i = 0;
	finished = 0;
	while (i < data->nb_philo)
	{
		pthread_mutex_lock(&data->philos[i].meal_mutex);
		meals = data->philos[i].nb_meals;
		pthread_mutex_unlock(&data->philos[i].meal_mutex);
		if (meals >= data->nb_must_eat)
			finished++;
		i++;
	}
	if (finished == data->nb_philo)
	{
		pthread_mutex_lock(&data->status_mutex);
		data->stop_sumulation = true;
		pthread_mutex_unlock(&data->status_mutex);
	}
}

bool	set_continue(t_data *data)
{
	bool	result;

	pthread_mutex_lock(&data->status_mutex);
	result = !data->stop_sumulation;
	pthread_mutex_unlock(&data->status_mutex);
	return (result);
}

/* int	is_dead(t_data *data, int i)
{
	pthread_mutex_lock(data->status_dead_mutex);
	if (data->philos[i].status == IS_DEAD)
	{
		pthread_mutex_unlock(data->status_dead_mutex);
		return (1);
	}
	pthread_mutex_unlock(data->status_dead_mutex);
	return (0);
} */
