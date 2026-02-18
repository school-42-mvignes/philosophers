/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 05:35:00 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/18 22:15:35 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	print_satus(t_data *data, t_philo *philo, int status)
{
	char	*love_msg;

	pthread_mutex_lock(&data->status_mutex);
	if (data->stop_sumulation == true)
	{
		pthread_mutex_unlock(&data->status_mutex);
		return ;
	}
	if (status == IS_DEAD)
	{
		data->stop_sumulation = true;
		love_msg = "died";
	}
	else if (status == IS_EATING)
		love_msg = "is eating";
	else if (status == IS_SLEEPING)
		love_msg = "is sleeping";
	else if (status == IS_THINKING)
		love_msg = "is thinking";
	else if (status == IS_FORK)
		love_msg = "has taken a fork";
	pthread_mutex_lock(&data->print_mutex);
	printf("%ld %d %s\n", get_time() - data->start_time, philo->id, love_msg);
	pthread_mutex_unlock(&data->print_mutex);
	pthread_mutex_unlock(&data->status_mutex);
}

static void	take_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->left);
		print_satus(philo->data, philo, IS_FORK);
		pthread_mutex_lock(philo->right);
		print_satus(philo->data, philo, IS_FORK);
	}
	else
	{
		pthread_mutex_lock(philo->right);
		print_satus(philo->data, philo, IS_FORK);
		pthread_mutex_lock(philo->left);
		print_satus(philo->data, philo, IS_FORK);
	}
}

static void	eat_routine(t_philo *philo)
{
	take_forks(philo);
	pthread_mutex_lock(&philo->meal_mutex);
	philo->time_last_eat = get_time();
	philo->nb_meals++;
	pthread_mutex_unlock(&philo->meal_mutex);
	print_satus(philo->data, philo, IS_EATING);
	ft_usleep(philo->data, philo->data->time_to_eat);
	pthread_mutex_unlock(philo->left);
	pthread_mutex_unlock(philo->right);
}

static void	curly_routine(t_data *data, t_philo *philo)
{
	int	think_time;
	int	time_to_think;

	think_time = 0;
	eat_routine(philo);
	print_satus(data, philo, IS_SLEEPING);
	ft_usleep(data, data->time_to_sleep);
	print_satus(data, philo, IS_THINKING);
	if (data->nb_philo % 2 != 0)
	{
		time_to_think = (data->time_to_eat * 2) - data->time_to_sleep;
		if (time_to_think < 0)
			time_to_think = 0;
		think_time = time_to_think;
	}
	if (think_time > 0)
		ft_usleep(data, think_time);
}

	// if (data->nb_philo % 2 == 0 && think_time == 0)
	// 	usleep(100);
		// if (data->nb_philo % 2 != 0)
		// 	ft_usleep(data, (data->time_to_eat * 2 - data->time_to_sleep));

void	*thread_routine(void *arg)
{
	t_philo	*philo;
	t_data	*data;

	philo = (t_philo *)arg;
	data = philo->data;
	pthread_mutex_lock(&data->start_mutex);
	pthread_mutex_unlock(&data->start_mutex);
	if (data->nb_philo == 1)
	{
		pthread_mutex_lock(philo->left);
		print_satus(data, philo, IS_FORK);
		ft_usleep(data, data->time_to_die);
		pthread_mutex_unlock(philo->left);
		return (NULL);
	}
	if (philo->id % 2 == 0)
		ft_usleep(data, data->time_to_eat / 2);
	if (data->nb_philo % 2 != 0 && philo->id == data->nb_philo)
		ft_usleep(data, data->time_to_eat * 2);
	while (set_continue(data))
		curly_routine(data, philo);
	return (NULL);
}
