/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 23:18:14 by mvignes           #+#    #+#             */
/*   Updated: 2026/03/02 21:20:33 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static int	start_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philo)
	{
		if (pthread_create(&data->philos[i].thread, NULL, thread_routine,
				&data->philos[i]) != 0)
			return (1);
		i++;
	}
	return (0);
}

static int	start_first_monitor(t_data *data)
{
	data->monitor_args[0] = (t_monitor){data, 0, 66};
	if (data->nb_philo < 66)
		data->monitor_args[0].max = data->nb_philo;
	if (pthread_create(&data->monitors[0], NULL, monitor_routine,
			&data->monitor_args[0]) != 0)
		return (1);
	if (data->nb_philo > 66)
	{
		data->monitor_args[1] = (t_monitor){data, 66, 132};
		if (data->nb_philo < 132)
			data->monitor_args[1].max = data->nb_philo;
		if (pthread_create(&data->monitors[1], NULL, monitor_routine,
				&data->monitor_args[1]) != 0)
			return (1);
	}
	return (0);
}

static int	start_monitors(t_data *data)
{
	if (start_first_monitor(data))
		return (1);
	if (data->nb_philo > 132)
	{
		data->monitor_args[2] = (t_monitor){data, 132, data->nb_philo};
		if (pthread_create(&data->monitors[2], NULL, monitor_routine,
				&data->monitor_args[2]) != 0)
			return (1);
	}
	if (data->nb_must_eat != -1)
	{
		if (pthread_create(&data->monitor_eat, NULL, monitor_all_eat,
				data) != 0)
			return (1);
	}
	return (0);
}

int	all_thread_simulation(t_data *data)
{
	int	i;

	i = 0;
	pthread_mutex_lock(&data->start_mutex);
	if (start_threads(data))
		return (1);
	if (start_monitors(data))
		return (1);
	data->start_time = get_time();
	i = 0;
	while (i < data->nb_philo)
	{
		data->philos[i].time_last_eat = data->start_time;
		i++;
	}
	pthread_mutex_unlock(&data->start_mutex);
	return (0);
}

int	main(int ac, char *av[])
{
	t_data	data;

	memset(&data, 0, (sizeof(t_data)));
	if (ac < 5 || ac > 6)
	{
		write(2, "Error : There are not the right number of arguments\n", 52);
		return (1);
	}
	if (init_data(&data, av))
	{
		write(2, "Error : initialization failed\n", 30);
		return (1);
	}
	if (all_thread_simulation(&data))
	{
		write(2, "Error : thread creation failed\n", 31);
		close_all(&data);
		return (1);
	}
	close_all(&data);
	return (0);
}
