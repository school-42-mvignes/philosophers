/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 05:38:27 by mvignes           #+#    #+#             */
/*   Updated: 2026/03/02 23:23:17 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo_bonus.h"

static int	open_meal_sems(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philo)
	{
		sem_unlink(data->philos[i].meal_sem_name);
		data->philos[i].meal_sem = sem_open(data->philos[i].meal_sem_name,
				O_CREAT, 0644, 1);
		if (data->philos[i].meal_sem == SEM_FAILED)
			return (1);
		i++;
	}
	return (0);
}

int	init_semaphores(t_data *data)
{
	sem_unlink(SEM_FORKS);
	sem_unlink(SEM_PRINT);
	sem_unlink(SEM_DEAD);
	sem_unlink(SEM_MEAL_DONE);
	data->forks = sem_open(SEM_FORKS, O_CREAT, 0644, data->nb_philo);
	if (data->forks == SEM_FAILED)
		return (1);
	data->print_sem = sem_open(SEM_PRINT, O_CREAT, 0644, 1);
	if (data->print_sem == SEM_FAILED)
		return (1);
	data->dead_sem = sem_open(SEM_DEAD, O_CREAT, 0644, 0);
	if (data->dead_sem == SEM_FAILED)
		return (1);
	data->meal_done_sem = sem_open(SEM_MEAL_DONE, O_CREAT, 0644, 0);
	if (data->meal_done_sem == SEM_FAILED)
		return (1);
	if (open_meal_sems(data))
		return (1);
	return (0);
}

int	init_philo(t_data *data)
{
	int	i;

	data->philos = malloc(sizeof(t_philo) * (data->nb_philo));
	if (!data->philos)
		return (1);
	i = 0;
	while (i < data->nb_philo)
	{
		data->philos[i].id = i + 1;
		data->philos[i].pid = -1;
		data->philos[i].nb_meals = 0;
		data->philos[i].data = data;
		data->philos[i].start_time = 0;
		data->philos[i].time_last_eat = 0;
		ft_itoa_sem(data->philos[i].meal_sem_name, i);
		i++;
	}
	return (0);
}

int	init_data(t_data *data, char *av[])
{
	if (!av[1] || !av[2] || !av[3] || !av[4])
		write(2, "Error : There is a problem with the arguments given\n", 52);
	data->nb_philo = check_data(av[1]);
	data->time_to_die = check_data(av[2]);
	data->time_to_eat = check_data(av[3]);
	data->time_to_sleep = check_data(av[4]);
	if (av[5])
		data->nb_must_eat = check_data(av[5]);
	else
		data->nb_must_eat = -1;
	if (init_philo(data))
		return (1);
	if (init_semaphores(data))
		return (1);
	return (0);
}
