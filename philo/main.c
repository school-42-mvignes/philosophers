/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 23:18:14 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/06 00:47:28 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char *av[])
{
	t_data	data;

	memset(&data, 0, (sizeof(t_data)));
	if (ac < 5 || ac > 6)
		write(2, "Error : There are not the right number of arguments\n", 52);
	else
	{
		init_data(&data, av);
		// printf("data.nb_philo = %d, data.time_to_die = %d, data.time_to_eat = %d, data.time_to_sleep = %d, data.nb_must_eat = %d\n",
		// data.nb_philo, data.time_to_die, data.time_to_eat, data.time_to_sleep, data.nb_must_eat);
		// printf("JE SUIS PASSER PAR ICI\n");
	}
	// if (data.nb_philo == 1)
	// 	one_philo(&data);
}
