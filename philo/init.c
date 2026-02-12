/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 05:38:27 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/11 17:03:40 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_philo(t_data *data)
{
	int	i;
	int	ret;

	data->philos = malloc(sizeof(t_philo) * (data->nb_philo));
	i = 0;
	while (i < data->nb_philo)
	{
		printf("\n\ni = %d\n", i); // sup
		data->philos[i].id = i + 1;
		data->philos[i].left = &data->forks[i % data->nb_philo];
		data->philos[i].right = &data->forks[(i + 1) % (data->nb_philo)];
		data->philos[i].status = IS_INIT;
		data->philos[i].data = data;
		printf("status = %d\n", data->philos->status);
		printf("fork left = %d, fork right = %d\n", i % data->nb_philo, (i + 1) % (data->nb_philo)); // sup
		ret = pthread_create(&data->philos[i].thread, NULL, thread_routine, &data->philos[i]);
		if (ret)
		{
			printf("ERREUR CREATE PTHREAD\n"); // sup
			return (1);
		}
		printf("id philo = %u\n", &data->philos[i].thread); // sup
		usleep(500);
		i++;
	}
	return (0);
}

int	init_forks(t_data *data)
{
	int	i;

	data->print_mutex = malloc(sizeof(pthread_mutex_t));
	if (!&data->print_mutex)
		return (1);
	data->status_mutex = malloc(sizeof(pthread_mutex_t));
	if (!&data->status_mutex)
		return (1);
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

void	init_data(t_data *data, char *av[])
{
	int	ret;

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
	// gerer mutex print et monitor ?
	if (init_forks(data))
	{
		printf("JESUISLA\n");
		return (1); // faire une fonction qui detruit tout
	}
	if (init_philo(data))
	{
		printf("JESUISLA\n");
		return (1); // faire une fonction qui detruit tout
	}
	ret = pthread_create(&data->monitor, NULL, philo_get_dead, data);
	if (ret)
	{
		printf("ERREUR CREATE PTHREAD\n"); // sup
		return (1); // faire une fonction qui detruit tout
	}
}
