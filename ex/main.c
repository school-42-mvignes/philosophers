/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 18:07:31 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/09 18:50:21 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ex.h"

void	routine(int	res)
{
	int	i;

	i = 0;
	while (i < 3)
	{
		printf("res = %i\n", res);
		i ++;
		res++;
	}
}

int	main(void)
{
	int			res;
	pthread_t	philo1;
	pthread_t	philo2;
	// pthread_t	philo3;
	// pthread_t	philo4;
	// pthread_t	philo5;

	res = 0;
	// routine(res);
	// routine(res);
	pthread_create(&philo1, NULL, routine, res);
	pthread_create(&philo2, NULL, routine, res);
	return (0);
}