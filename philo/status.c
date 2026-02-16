/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   status.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 16:29:48 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/16 21:27:10 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	set_dead(t_data *data, int i)
{
	pthread_mutex_lock(&data->print_mutex);
	printf("%ld %d died\n", get_time() - data->start_time, data->philos[i].id);
	pthread_mutex_unlock(&data->print_mutex);
}

void	set_eating(t_data *data, int i)
{
	pthread_mutex_lock(&data->status_mutex);
	if (data->stop_sumulation == true)
	{
		pthread_mutex_unlock(&data->status_mutex);
		return ;
	}
	pthread_mutex_unlock(&data->status_mutex);
	pthread_mutex_lock(&data->print_mutex);
	printf("%ld %d is eating\n", get_time() - data->start_time, i + 1);
	pthread_mutex_unlock(&data->print_mutex);
	pthread_mutex_lock(&data->philos[i].meal_mutex);
	data->philos[i].nb_meals++;
	pthread_mutex_unlock(&data->philos[i].meal_mutex);
}

void	set_sleeping(t_data *data, int i)
{
	pthread_mutex_lock(&data->status_mutex);
	if (data->stop_sumulation)
	{
		pthread_mutex_unlock(&data->status_mutex);
		return ;
	}
	pthread_mutex_unlock(&data->status_mutex);
	pthread_mutex_lock(&data->print_mutex);
	printf("%ld %d is sleeping\n", get_time() - data->start_time, i + 1);
	pthread_mutex_unlock(&data->print_mutex);
}

void	set_thinking(t_data *data, int i)
{
	pthread_mutex_lock(&data->print_mutex);
	data->philos[i].status = IS_THINKING;
	if (set_continue(data))
		printf("%ld %d is thinking\n", get_time() - data->start_time, i + 1);
	pthread_mutex_unlock(&data->print_mutex);
}

void	set_fork(t_data *data, int id)
{
	pthread_mutex_lock(&data->status_mutex);
	if (data->stop_sumulation == true)
	{
		pthread_mutex_unlock(&data->status_mutex);
		return ;
	}
	pthread_mutex_unlock(&data->status_mutex);
	pthread_mutex_lock(&data->print_mutex);
	printf("%ld %d has taken a fork\n", get_time() - data->start_time,
		data->philos[id].id);
	pthread_mutex_unlock(&data->print_mutex);
}
