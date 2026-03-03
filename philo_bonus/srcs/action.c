/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 05:35:00 by mvignes           #+#    #+#             */
/*   Updated: 2026/03/03 10:59:29 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo_bonus.h"

void	print_status(t_data *data, t_philo *philo, int status)
{
	char	*love_msg;

	if (status == IS_DEAD)
		love_msg = "died";
	else if (status == IS_EATING)
		love_msg = "is eating";
	else if (status == IS_SLEEPING)
		love_msg = "is sleeping";
	else if (status == IS_THINKING)
		love_msg = "is thinking";
	else
		love_msg = "has taken a fork";
	sem_wait(data->print_sem);
	printf("%ld %d %s\n", get_time() - data->start_time, philo->id, love_msg);
	if (status != IS_DEAD)
		sem_post(data->print_sem);
}

static void	eat_routine(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	sem_wait(philo->data->forks);
	print_status(philo->data, philo, IS_FORK);
	sem_wait(philo->data->forks);
	print_status(philo->data, philo, IS_FORK);
	sem_wait(philo->meal_sem);
	if (get_time() - philo->time_last_eat >= data->time_to_die)
	{
		sem_post(philo->meal_sem);
		return ;
	}
	philo->time_last_eat = get_time();
	philo->nb_meals++;
	sem_post(philo->meal_sem);
	print_status(data, philo, IS_EATING);
	ft_usleep(data, data->time_to_eat);
	sem_post(philo->data->forks);
	sem_post(philo->data->forks);
}

static void	think_time(t_data *data)
{
	long	wait;

	if (data->nb_philo % 2 == 0)
		return ;
	wait = data->time_to_eat * 2 - data->time_to_sleep;
	if (wait <= 0)
		return ;
	ft_usleep(data, wait);
}

static void	curly_routine(t_data *data, t_philo *philo)
{
	eat_routine(philo);
	if (data->nb_must_eat != -1 && philo->nb_meals >= data->nb_must_eat)
	{
		sem_post(data->meal_done_sem);
		return ;
	}
	print_status(data, philo, IS_SLEEPING);
	ft_usleep(data, data->time_to_sleep);
	print_status(data, philo, IS_THINKING);
	think_time(data);
}

void	philo_process(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	philo->time_last_eat = get_time();
	if (data->nb_philo == 1)
	{
		sem_wait(data->forks);
		print_status(data, philo, IS_FORK);
		ft_usleep(data, data->time_to_die);
		print_status(data, philo, IS_DEAD);
		sem_post(data->dead_sem);
		exit(0);
	}
	if (pthread_create(&philo->monitor, NULL, monitor_routine, philo))
		exit(1);
	if (philo->id % 2 == 0)
		ft_usleep(data, data->time_to_eat / 2);
	while (data->nb_must_eat == -1 || philo->nb_meals < data->nb_must_eat)
		curly_routine(data, philo);
	pthread_join(philo->monitor, NULL);
	exit(0);
}
