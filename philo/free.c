/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 03:28:26 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/06 03:37:54 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	delete_forks(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philo)
	{
		// detruire tout le tableau
		i++;
	}
	free(data->forks);
}

void	delete_philo(t_data *data)
{
	int i;

	i = 0;
	while (i < data->nb_philo)
	{
		// detruire tout le tableau
		i++;
	}
}

void	close_all(t_data *data)
{
	if (data->monitor)
		// delete
	if (&data->print_mutex)
		// delet
	if (data->forks)
		delete_forks(data);
	if (data->philosophers)
		delete_philo(data);
}
