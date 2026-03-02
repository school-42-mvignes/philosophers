/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_and_monitor.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/14 22:39:46 by mvignes           #+#    #+#             */
/*   Updated: 2026/03/02 21:17:06 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo_bonus.h"

long	get_time(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

bool	is_alive(t_data *data, t_philo *philo)
{
	long	elapsed;

	if (!philo)
		return (true);
	sem_wait(philo->meal_sem);
	elapsed = get_time() - philo->time_last_eat;
	sem_post(philo->meal_sem);
	if (elapsed >= data->time_to_die)
		return (false);
	return (true);
}

int	status_meal(t_data *data, t_philo *philo)
{
	sem_wait(philo->meal_sem);
	if (data->nb_must_eat != -1 && philo->nb_meals >= data->nb_must_eat)
	{
		sem_post(philo->meal_sem);
		return (1);
	}
	sem_post(philo->meal_sem);
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_philo	*philo;
	t_data	*data;

	philo = (t_philo *)arg;
	data = philo->data;
	while (1)
	{
		if (status_meal(data, philo))
		{
			break ;
		}
		if (get_time() - philo->time_last_eat >= data->time_to_die)
		{
			print_status(data, philo, IS_DEAD);
			sem_post(data->dead_sem);
			exit(1);
		}
		sem_post(philo->meal_sem);
		ft_usleep(data, 1);
	}
	return (NULL);
}

int	main(int ac, char *av[])
{
	t_data	data;

	memset(&data, 0, sizeof(t_data));
	if (ac < 5 || ac > 6)
	{
		write(2, "Error : wrong number of arguments\n", 34);
		return (1);
	}
	if (init_data(&data, av))
	{
		write(2, "Error : initialization failed\n", 30);
		return (1);
	}
	if (start_processes(&data))
	{
		write(2, "Error : fork failed\n", 20);
		close_all(&data, 0);
		return (1);
	}
	wait_end(&data);
	close_all(&data, data.nb_philo);
	return (0);
}
