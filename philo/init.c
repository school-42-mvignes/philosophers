/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 05:38:27 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/15 16:52:44 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_philo(t_data *data) // 1
{
	int i;
	int ret;

	data->philos = malloc(sizeof(t_philo) * (data->nb_philo));
	i = 0;
	while (i < data->nb_philo)
	{
		// if (data->nb_philo % 2 != 0 && data->philos[i].id == data->nb_philo)
		// 	ft_usleep(data, data->time_to_eat / 8);
		data->philos[i].id = i + 1;
		data->philos[i].left = &data->forks[i % data->nb_philo];
		data->philos[i].right = &data->forks[(i + 1) % (data->nb_philo)];
		data->philos[i].status = IS_INIT;
		data->philos[i].data = data;
		data->philos[i].time_last_eat = get_time();

		ret = pthread_create(&data->philos[i].thread, NULL, thread_routine,
				&data->philos[i]);
		if (ret)
			return (1);
		i++;
	}
	return (0);
}

int	init_forks(t_data *data) // 2
{
	int i;

	data->print_mutex = malloc(sizeof(pthread_mutex_t));
	if (!&data->print_mutex)
		return (1);
	data->status_mutex = malloc(sizeof(pthread_mutex_t));
	if (!&data->status_mutex)
		return (1);
	data->status_dead_mutex = malloc(sizeof(pthread_mutex_t));
	if (!&data->status_dead_mutex)
		return (1);
	data->set_time_mutex = malloc(sizeof(pthread_mutex_t));
	if (!&data->set_time_mutex)
		return (1);
/* 	data->check_round_mutex = malloc(sizeof(pthread_mutex_t));
	if (!&data->check_round_mutex)
		return (1); */
	data->forks = malloc(sizeof(pthread_mutex_t) * (data->nb_philo));
	i = 0;
	while (i < data->nb_philo)
	{
		pthread_mutex_init(&data->forks[i], NULL);
		if (!&data->forks[i])
			return (1);
		i++;
	}
	return (0);
}

int	init_data(t_data *data, char *av[]) // 3
{
	int ret;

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

	data->stop_sumulation = true;
	data->start_time = get_time();
	if (init_forks(data))
		return (1);
	if (init_philo(data))
		return (1);
	ret = pthread_create(&data->monitor, NULL, philo_get_dead, data);
	if (ret)
		return (1);
	return (0);
}
