/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   status.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 16:29:48 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/12 01:20:15 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	set_dead(t_data *data, int i)
{
	data->philos[i].status = IS_DEAD;
	data->stop_sumulation = false;
	printf("%ld %d died\n",
		get_time() - data->start_time,
		data->philos[i].id);
}

void	set_thinking(t_data *data, int i)
{
	data->philos[i].status = IS_THINKING;
	printf("%ld %d thinking\n",
		get_time() - data->start_time,
		data->philos[i].id);
}

void	set_eating(t_data *data, int i)
{
	data->philos[i].status = IS_EATING;
	printf("%ld %d eating\n",
		get_time() - data->start_time,
		data->philos[i].id);
}

void	set_sleeping(t_data *data, int i)
{
	data->philos[i].status = IS_SLEEPING;
	printf("%ld %d sleeping\n",
		get_time() - data->start_time,
		data->philos[i].id);
}
