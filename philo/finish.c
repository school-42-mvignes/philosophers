/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   finish.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 03:28:26 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/14 20:40:36 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	delete_forks(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philo)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	free(data->forks);
}

static void	delete_mutex(t_data *data)
{
	if (data->print_mutex)
	{
		pthread_mutex_destroy(data->print_mutex);
		free(data->print_mutex);
	}
	if (data->status_mutex)
	{
		pthread_mutex_destroy(data->status_mutex);
		free(data->status_mutex);
	}
/* 	if (data->status_dead_mutex)
	{
		pthread_mutex_destroy(data->status_dead_mutex);
		free(data->status_dead_mutex);
	} */
	if (data->set_time_mutex)
	{
		pthread_mutex_destroy(data->set_time_mutex);
		free(data->set_time_mutex);
	}
	if (data->check_round_mutex)
	{
		pthread_mutex_destroy(data->check_round_mutex);
		free(data->check_round_mutex);
	}
}

static void	delete_philo(t_data *data)
{
	if (data->philos)
	{
		free(data->philos);
		data->philos = NULL;
	}
}

void	close_all(t_data *data)
{
	int	i;

	i = 0;
	if (data->monitor)
		pthread_join(data->monitor, NULL);
	while (i < data->nb_philo)
	{
		pthread_join(data->philos[i].thread, NULL);
		i++;
	}
	if (data->forks)
		delete_forks(data);
	delete_mutex(data);
	if (data->philos)
		delete_philo(data);
}

