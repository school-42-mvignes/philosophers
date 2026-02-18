/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 05:38:27 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/18 22:15:46 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	init_philo(t_data *data)
{
	int	i;

	data->philos = malloc(sizeof(t_philo) * (data->nb_philo));
	if (!data->philos)
		return (1);
	i = 0;
	while (i < data->nb_philo)
	{
		data->philos[i].id = i + 1;
		data->philos[i].left = &data->forks[i];
		data->philos[i].right = &data->forks[(i + 1) % data->nb_philo];
		data->philos[i].status = IS_INIT;
		data->philos[i].data = data;
		data->philos[i].start_time = get_time();
		data->philos[i].nb_meals = 0;
		if (pthread_mutex_init(&data->philos[i].meal_mutex, NULL) != 0)
			return (1);
		i++;
	}
	return (0);
}

int	init_mutex(t_data *data)
{
	if (pthread_mutex_init(&data->print_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&data->status_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&data->status_dead_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&data->set_time_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&data->start_mutex, NULL) != 0)
		return (1);
	return (0);
}

int	init_forks(t_data *data)
{
	int	i;

	i = 0;
	data->forks = malloc(sizeof(pthread_mutex_t) * (data->nb_philo));
	if (!data->forks)
		return (1);
	while (i < data->nb_philo)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
		{
			while (--i >= 0)
				pthread_mutex_destroy(&data->forks[i]);
			free(data->forks);
			return (1);
		}
		i++;
	}
	return (0);
}

int	init_data(t_data *data, char *av[])
{
	if (!av[1] || !av[2] || !av[3] || !av[4])
		error_format();
	data->nb_philo = check_data(av[1]);
	data->time_to_die = check_data(av[2]);
	data->time_to_eat = check_data(av[3]);
	data->time_to_sleep = check_data(av[4]);
	if (av[5])
		data->nb_must_eat = check_data(av[5]);
	else
		data->nb_must_eat = -1;
	if (init_forks(data))
		return (1);
	if (init_mutex(data))
		return (1);
	if (init_philo(data))
		return (1);
	data->stop_sumulation = false;
	return (0);
}
