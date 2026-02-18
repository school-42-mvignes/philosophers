/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   finish.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 03:28:26 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/18 22:15:44 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static void	join_monitors(t_data *data)
{
	if (data->monitors[0])
		pthread_join(data->monitors[0], NULL);
	if (data->nb_philo > 66 && data->monitors[1])
		pthread_join(data->monitors[1], NULL);
	if (data->nb_philo > 132 && data->monitors[2])
		pthread_join(data->monitors[2], NULL);
	if (data->nb_must_eat != -1 && data->monitor_eat)
		pthread_join(data->monitor_eat, NULL);
}

static void	destroy_mutex(t_data *data)
{
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->status_mutex);
	pthread_mutex_destroy(&data->status_dead_mutex);
	pthread_mutex_destroy(&data->set_time_mutex);
	pthread_mutex_destroy(&data->start_mutex);
}

void	close_all(t_data *data)
{
	int	i;

	i = 0;
	join_monitors(data);
	while (i < data->nb_philo)
	{
		pthread_join(data->philos[i].thread, NULL);
		pthread_mutex_destroy(&data->philos[i].meal_mutex);
		i++;
	}
	if (data->forks)
	{
		i = 0;
		while (i < data->nb_philo)
		{
			pthread_mutex_destroy(&data->forks[i]);
			i++;
		}
		free(data->forks);
	}
	destroy_mutex(data);
	if (data->philos)
		free(data->philos);
	exit(EXIT_SUCCESS);
}
