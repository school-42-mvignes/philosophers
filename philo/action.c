/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 05:35:00 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/14 22:04:20 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_time(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

void	check_all_eat(t_data *data)
{
	int	i;
	int	finished;

	if (data->nb_must_eat == -1)
		return;
	finished = 0;
	i = 0;
	while (i < data->nb_philo)
	{
		pthread_mutex_lock(data->set_time_mutex);
		if (data->philos[i].nb_meals >= data->nb_must_eat)
			finished++;
		pthread_mutex_unlock(data->set_time_mutex);
		i++;
	}
	if (finished == data->nb_philo)
		data->stop_sumulation = false;
}

bool	set_continue(t_data *data)
{
	bool	result;

	check_all_eat(data);
	pthread_mutex_lock(data->status_mutex);
	result = data->stop_sumulation;
	pthread_mutex_unlock(data->status_mutex);
	return (result);
}

/* void	print_test(t_data *data, int id)
{
	printf("\n\n\nstatus is dead ? = %d\n", data->philos[id].status);
	set_dead(data, id);

	printf("il a bien vu le status dead\n");
	printf("philo %d, last eat = %d, start eat = %d, time to die = %d\n",
		data->philos[id].id, data->philos[id].time_last_eat, data->start_time, data->time_to_die);
} */

void	*philo_get_dead(void *arg)
{
	t_data *data;
	int	i;
	// long	time;

	data = arg;
	i = 0;
	while (set_continue(data))
	{
		pthread_mutex_lock(data->set_time_mutex);
		
		// time = get_time();
		if (get_time() > (data->philos[i].time_last_eat + data->time_to_die))
		{
			// printf("\n\n\nstatus is dead ? = %d\n", data->philos[i].status);
			// printf("dans philo get dead : philo %d, last eat = %ld, get time = %ld, time to die = %ld\n",
			// 	data->philos[i].id, data->philos[i].time_last_eat, get_time(), data->time_to_die);
			set_dead(data, i);
		}
		pthread_mutex_unlock(data->set_time_mutex);
		i = (i + 1) % data->nb_philo;
		// usleep(500);
	}
	return (NULL);
}

void	philo_eat(t_data *data, t_philo *philo)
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

	pthread_mutex_unlock(philo->left);
	pthread_mutex_unlock(philo->right);
	usleep(data->time_to_eat * 1000);
}

// check_round_mutex
int	check_finish_round(t_data *data)
{
	int	i;
	int	max_meals;

	i = 0;
	max_meals = 0;
	while (i < data->nb_philo)
	{
		pthread_mutex_lock(data->check_round_mutex);
		if (data->philos[i].nb_meals > max_meals)
			max_meals = data->philos[i].nb_meals;
		pthread_mutex_unlock(data->check_round_mutex);
		i++;
	}
	i = 0;
	while (i < data->nb_philo)
	{
		pthread_mutex_lock(data->check_round_mutex);
		if (data->philos[i].nb_meals != max_meals)
		{
			pthread_mutex_unlock(data->check_round_mutex);
			return (1);
		}
		pthread_mutex_unlock(data->check_round_mutex);
	}
	return (0);
}

void	philo_sleep_and_think(t_data *data, t_philo *philo)
{
	// en attendant que les autres philo mange
	set_sleeping(data, philo->id - 1);
	usleep(data->time_to_sleep * 1000);
	// if (check_finish_round(data))
	set_thinking(data, philo->id - 1);
}

int	is_dead(t_data *data, int i)
{
	pthread_mutex_lock(data->status_dead_mutex);
	if (data->philos[i].status == IS_DEAD)
	{
		pthread_mutex_unlock(data->status_dead_mutex);
		return (1);
	}
	pthread_mutex_unlock(data->status_dead_mutex);
	return (0);	
}

void	*thread_routine(void *philosopher)
{
	t_philo	*philo;

	philo = philosopher;
	if (philo->data->nb_philo == 1)
	{
		pthread_mutex_lock(philo->left);
		set_fork(philo->data, 0, true);
		usleep(philo->data->time_to_die * 1000);
		pthread_mutex_unlock(philo->left);
		return (NULL);
	}
	while (set_continue(philo->data)) // philo->data->stop_sumulation == true
	{
		// printf("\n\nje suis le philo numero %d, nb_meals = %d\n", philo->id, philo->nb_meals);
		if (is_dead(philo->data, philo->id))
			break;
		philo_eat(philo->data, philo);
		if (is_dead(philo->data, philo->id))
			break;
		philo_sleep_and_think(philo->data, philo);
		usleep(1000);
	}
	return (NULL);
}
