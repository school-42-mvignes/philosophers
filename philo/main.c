/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 23:18:14 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/13 14:14:33 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char *av[])
{
	t_data	data;

	memset(&data, 0, (sizeof(t_data)));
	if (ac < 5 || ac > 6)
		write(2, "Error : There are not the right number of arguments\n", 52);
	if (init_data(&data, av))
		printf("ERREUR DANS INIT DATA\n");
	close_all(&data);
}
