/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 05:35:00 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/15 18:02:44 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*philo_get_dead(void *arg)
{
	t_data	*data;
	int		i;

	data = arg;
	i = 0;
	while (set_continue(data))
	{
		pthread_mutex_lock(data->set_time_mutex);
		if (get_time() > (data->philos[i].time_last_eat + data->time_to_die))
		{
			pthread_mutex_unlock(data->set_time_mutex);
			set_dead(data, i);
			return (NULL);
		}
		pthread_mutex_unlock(data->set_time_mutex);
		i = (i + 1) % data->nb_philo;
		usleep(500);
	}
	return (NULL);
}

static void	philo_eat(t_data *data, t_philo *philo)
{
	bool	left_or_right;

	pthread_mutex_lock(philo->left);
	left_or_right = true;
	set_fork(data, philo->id - 1, left_or_right);
	pthread_mutex_lock(philo->right);
	left_or_right = false;
	set_fork(data, philo->id - 1, left_or_right);
	pthread_mutex_lock(data->set_time_mutex);
	philo->time_last_eat = get_time();
	pthread_mutex_unlock(data->set_time_mutex);
	set_eating(data, philo->id - 1);
	ft_usleep(data, data->time_to_eat);
	pthread_mutex_unlock(philo->left);
	pthread_mutex_unlock(philo->right);
}

static void	philo_eat2(t_data *data, t_philo *philo)
{
	bool	left_or_right;

	pthread_mutex_lock(philo->right);
	left_or_right = false;
	set_fork(data, philo->id - 1, left_or_right);
	pthread_mutex_lock(philo->left);
	left_or_right = true;
	set_fork(data, philo->id - 1, left_or_right);
	pthread_mutex_lock(data->set_time_mutex);
	philo->time_last_eat = get_time();
	pthread_mutex_unlock(data->set_time_mutex);
	set_eating(data, philo->id - 1);
	ft_usleep(data, data->time_to_eat);
	pthread_mutex_unlock(philo->right);
	pthread_mutex_unlock(philo->left);
}




static int	manager_eating(t_data *data, t_philo *philo)
{
	if (data->nb_philo == 1)
	{
		pthread_mutex_lock(philo->left);
		set_fork(philo->data, 0, true);
		pthread_mutex_unlock(philo->left);
		ft_usleep(data, data->time_to_eat);
		return (1);
	}
	if (data->nb_philo % 2 == 0)
	{
		if (philo->id % 2 == 0)
			philo_eat(philo->data, philo);
		else
			philo_eat2(philo->data, philo);
	}
	else // a faire plutard
	{
		// if (data->nb_philo % 2 != 0 && philo->id == data->nb_philo)
		// 	ft_usleep(philo->data, philo->data->time_to_die / 2);
		if (philo->id % 2 == 0 || philo->id == data->nb_philo)
			philo_eat(philo->data, philo);
		else
			philo_eat2(philo->data, philo);
	}
	return (0);
}

void	*thread_routine(void *philosopher)
{
	t_philo	*philo;

	philo = philosopher;
	if (philo->data->nb_philo % 2 != 0 && philo->id == philo->data->nb_philo)
		ft_usleep(philo->data, philo->data->time_to_die / 2);
	while (set_continue(philo->data)) // philo->data->stop_sumulation == true
	{
		if (is_dead(philo->data, philo->id) == 0)
			if (manager_eating(philo->data, philo))
				return (NULL);
		if (is_dead(philo->data, philo->id) == 0)
		{
			set_sleeping(philo->data, philo->id - 1);
			ft_usleep(philo->data, philo->data->time_to_sleep);
		}
		if (is_dead(philo->data, philo->id) == 0)
			set_thinking(philo->data, philo->id - 1);
	}
	return (NULL);
}
