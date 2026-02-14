/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   status.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 16:29:48 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/14 22:36:07 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	set_dead(t_data *data, int id)
{
/* 	pthread_mutex_lock(data->status_mutex);
	if (data->philos[id].status == IS_DEAD)
	{
		pthread_mutex_unlock(data->status_mutex);
		return ;
	}
	pthread_mutex_unlock(data->status_mutex); */
	
	pthread_mutex_lock(data->status_mutex);
	data->stop_sumulation = false;
	data->philos[id].status = IS_DEAD;
	pthread_mutex_unlock(data->status_mutex);
	pthread_mutex_lock(data->print_mutex);
	printf("%ld %d died\n", get_time() - data->start_time,
		data->philos[id].id);
	pthread_mutex_unlock(data->print_mutex);
}

void	set_thinking(t_data *data, int id)
{
/* 	pthread_mutex_lock(data->status_mutex);
	if (data->philos[id].status == IS_DEAD)
	{
		pthread_mutex_unlock(data->status_mutex);
		return ;
	}
	pthread_mutex_unlock(data->status_mutex); */

	pthread_mutex_lock(data->status_mutex);
	data->philos[id - 1].status = IS_THINKING;
	pthread_mutex_unlock(data->status_mutex);
	pthread_mutex_lock(data->print_mutex);
	printf("%ld %d thinking\n", get_time() - data->start_time,
		data->philos[id].id);
	pthread_mutex_unlock(data->print_mutex);
}

void	set_eating(t_data *data, int id)
{
/* 	pthread_mutex_lock(data->status_mutex);
	if (data->philos[id].status == IS_DEAD)
	{
		pthread_mutex_unlock(data->status_mutex);
		return ;
	}
	pthread_mutex_unlock(data->status_mutex); */

	pthread_mutex_lock(data->status_mutex);
	data->philos[id].status = IS_EATING;
	pthread_mutex_unlock(data->status_mutex);
	data->philos[id].nb_meals++;
	pthread_mutex_lock(data->print_mutex);
	printf("%ld %d eating\n", get_time() - data->start_time,
		data->philos[id].id);
	pthread_mutex_unlock(data->print_mutex);
}

void	set_sleeping(t_data *data, int id)
{
/* 	pthread_mutex_lock(data->status_mutex);
	if (data->philos[id].status == IS_DEAD)
	{
		pthread_mutex_unlock(data->status_mutex);
		return ;
	}
	pthread_mutex_unlock(data->status_mutex); */

	pthread_mutex_lock(data->status_mutex);
	data->philos[id].status = IS_SLEEPING;
	pthread_mutex_unlock(data->status_mutex);
	pthread_mutex_lock(data->print_mutex);
	printf("%ld %d sleeping\n", get_time() - data->start_time,
		data->philos[id].id);
	pthread_mutex_unlock(data->print_mutex);
}

void	set_fork(t_data *data, int id, bool i)
{
	if (i)
	{
		pthread_mutex_lock(data->print_mutex);
		printf("%ld %d fork left\n", get_time() - data->start_time,
			data->philos[id].id);
		pthread_mutex_unlock(data->print_mutex);
	}
	else
	{
		pthread_mutex_lock(data->print_mutex);
		printf("%ld %d fork right\n", get_time() - data->start_time,
			data->philos[id].id);
		pthread_mutex_unlock(data->print_mutex);
	}
}