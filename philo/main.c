/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 23:18:14 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/16 20:59:24 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	all_thread_simulation(t_data *data)
{
	int	i;

	i = 0;
	data->start_time = get_time();
	while (i < data->nb_philo)
	{
		data->philos[i].time_last_eat = data->start_time;
		if (pthread_create(&data->philos[i].thread, NULL, thread_routine,
				&data->philos[i]) != 0)
			return (1);
		i++;
	}
	if (pthread_create(&data->monitor, NULL, philo_get_dead, data) != 0)
		return (1);
	return (0);
}

int	main(int ac, char *av[])
{
	t_data	data;

	memset(&data, 0, (sizeof(t_data)));
	if (ac < 5 || ac > 6)
		write(2, "Error : There are not the right number of arguments\n", 52);
	if (init_data(&data, av))
		printf("ERREUR DANS INIT DATA\n");
	if (all_thread_simulation(&data))
		printf("PROUBLEME SIMULATION\n");
	close_all(&data);
}
