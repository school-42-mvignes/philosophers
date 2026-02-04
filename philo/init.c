/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 05:38:27 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/06 05:36:56 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

//////////////////////////////////

//////////////////////////////////

void	init_philo(t_data *data)
{
	int	i;

	data->philosophers = malloc(sizeof(t_philo) * (data->nb_philo));
	i = 0;
	while (i < data->nb_philo)
	{
		printf("i = %d\n", i);
		data->philosophers[i].id = i + 1;
		data->philosophers[i].left = data->forks[i % data->nb_philo];
		data->philosophers[i].right = data->forks[(i + 1) % (data->nb_philo)];
		pthread_create(&data->philosophers[i].thread, NULL, thread_routine, &data->philosophers[i]);
		printf("data->philosophers[%d].left = %d, data->philosophers[%d].right = %d\n",
			data->philosophers[i].id, i % data->nb_philo, data->philosophers[i].id, (i + 1) % (data->nb_philo));
		i++;
	}
}

int	init_forks(t_data *data)
{
	int	i;
	i = 0;
	data->forks = malloc(sizeof(pthread_mutex_t) * (data->nb_philo));
	while (i < data->nb_philo)
	{
		printf("JAI PAS COMPRIS I = %d\n", i);
		pthread_mutex_init(&data->forks[i], NULL);
		// if (!&data->forks[i])
		// 	return (1);
		i++;
	}
	return (0);
}

void	init_data(t_data *data, char *av[])
{
	if (!av[1] || !av[2] || !av[3] || !av[4])
		error_format();
	data->nb_philo = check_data(av[1]);// av[1] = data->nb_philo
	data->time_to_die = check_data(av[2]);// av[2] = data->time_to_die
	data->time_to_eat = check_data(av[3]);// av[3] = data->time_to_eat
	data->time_to_sleep = check_data(av[4]);// av[4] = data->time_to_sleep
	if (av[5])
		data->nb_must_eat = check_data(av[5]);
	else
		data->nb_must_eat = -1;// si il y a un av[5] = data->nb_must_eat sinon =-1

	// gerer mutex print et monitor ?
	init_forks(data);
	init_philo(data);
}
