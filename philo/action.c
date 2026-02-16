/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 05:35:00 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/16 15:02:23 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*philo_get_dead(void *arg)
{
	t_data	*data;
	int		i;
	long	tmp;

	data = arg;
	i = 0;
	ft_usleep(data, 1);
	while (set_continue(data))
	{
		pthread_mutex_lock(data->set_time_mutex);
		tmp = get_time() - data->philos[i].time_last_eat;
		if (tmp > data->time_to_die)
		{
			pthread_mutex_lock(data->status_mutex);
			data->stop_sumulation = false;
			pthread_mutex_unlock(data->status_mutex);
			set_dead(data, i);
			pthread_mutex_unlock(data->set_time_mutex);
			return (NULL);
		}
		pthread_mutex_unlock(data->set_time_mutex);
		i = (i + 1) % data->nb_philo;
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
	else
	{
		if (philo->id == data->nb_philo)
			philo_eat2(philo->data, philo);
		else if (philo->id % 2 == 0)
			philo_eat(philo->data, philo);
		else
			philo_eat2(philo->data, philo);
	}
	return (0);
}

/* int	is_all_philo_in_the_room(t_data *data)
{
	int	i;
	int	count;
	
	while (1)
	{
		i = 0;
		count = 0;
		while (data->philos[i].id <= data->nb_philo)
		{
			if (data->philos[i].status == IS_INIT)
				count++;
		}
		if (count == data->nb_philo)
			
	}
} */

void	*thread_routine(void *philosopher)
{
	t_philo	*philo;

	philo = philosopher;
	// while (is_all_philo_in_the_room(philo->data));
	// 	;
	pthread_mutex_lock(philo->in_action);
	if (philo->data->nb_philo % 2 != 0 && philo->id == philo->data->nb_philo)
		ft_usleep(philo->data, philo->data->time_to_die / 4);
	while (set_continue(philo->data))
	{
		if (manager_eating(philo->data, philo))
			return (NULL);
		set_sleeping(philo->data, philo->id - 1);
		ft_usleep(philo->data, philo->data->time_to_sleep);
		set_thinking(philo->data, philo->id - 1);
		if (philo->data->nb_philo % 2 != 0)
			ft_usleep(philo->data, philo->data->time_to_die / 4);
	}
	pthread_mutex_unlock(philo->in_action);
	pthread_mutex_destroy(philo->in_action);
	free(philo->in_action);
	return (NULL);
}
