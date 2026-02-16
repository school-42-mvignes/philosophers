/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 05:35:00 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/16 21:38:05 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/* void	*philo_get_dead(void *arg)
{
	t_data	*data;
	int		i;

	data = arg;
	while (1)
	{
		i = 0;
		while (i < data->nb_philo)
		{
			pthread_mutex_lock(&data->set_time_mutex);
			if (get_time() - data->philos[i].time_last_eat > data->time_to_die)
			{
				pthread_mutex_lock(&data->status_mutex);
				data->stop_sumulation = true;
				pthread_mutex_unlock(&data->status_mutex);
				set_dead(data, i);
				pthread_mutex_unlock(&data->set_time_mutex);
				return (NULL);
			}
			pthread_mutex_unlock(&data->set_time_mutex);
			i++;
		}
		check_all_eat(data);
		if (!set_continue(data))
			break ;
		usleep(1000);
	}
	return (NULL);
} */

static int	check_death(t_data *data, int i)
{
	pthread_mutex_lock(&data->set_time_mutex);
	if (get_time() - data->philos[i].time_last_eat > data->time_to_die)
	{
		pthread_mutex_lock(&data->status_mutex);
		data->stop_sumulation = true;
		pthread_mutex_unlock(&data->status_mutex);
		set_dead(data, i);
		pthread_mutex_unlock(&data->set_time_mutex);
		return (1);
	}
	pthread_mutex_unlock(&data->set_time_mutex);
	return (0);
}

void	*philo_get_dead(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	while (1)
	{
		i = 0;
		while (i < data->nb_philo)
		{
			if (check_death(data, i))
				return (NULL);
			i++;
		}
		check_all_eat(data);
		if (!set_continue(data))
			break ;
		usleep(1000);
	}
	return (NULL);
}

static void	philo_eat(t_data *data, t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->left);
		set_fork(data, philo->id - 1);
		pthread_mutex_lock(philo->right);
		set_fork(data, philo->id - 1);
	}
	else
	{
		pthread_mutex_lock(philo->right);
		set_fork(data, philo->id - 1);
		pthread_mutex_lock(philo->left);
		set_fork(data, philo->id - 1);
	}
	pthread_mutex_lock(&data->set_time_mutex);
	philo->time_last_eat = get_time();
	pthread_mutex_unlock(&data->set_time_mutex);
	set_eating(data, philo->id - 1);
	ft_usleep(data, data->time_to_eat);
	pthread_mutex_unlock(philo->left);
	pthread_mutex_unlock(philo->right);
}

static int	manager_eating(t_data *data, t_philo *philo)
{
	if (data->nb_philo == 1)
	{
		pthread_mutex_lock(philo->left);
		set_fork(data, 0);
		ft_usleep(data, data->time_to_die + 10);
		pthread_mutex_unlock(philo->left);
		return (1);
	}
	else
		philo_eat(data, philo);
	return (0);
}

void	*thread_routine(void *philosopher)
{
	t_philo	*philo;
	long	think_time;

	philo = philosopher;
	if (philo->id % 2 == 0)
		ft_usleep(philo->data, philo->data->time_to_eat / 10);
	while (set_continue(philo->data))
	{
		if (manager_eating(philo->data, philo))
			break ;
		set_sleeping(philo->data, philo->id - 1);
		ft_usleep(philo->data, philo->data->time_to_sleep);
		set_thinking(philo->data, philo->id - 1);
		if (philo->data->nb_philo % 2 != 0)
		{
			think_time = (philo->data->time_to_eat * 2)
				- philo->data->time_to_sleep;
			if (think_time > 0)
				ft_usleep(philo->data, think_time * 0.42);
		}
	}
	return (NULL);
}
