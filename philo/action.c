/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 05:35:00 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/13 15:56:37 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"


long	get_time(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

void	print_test(t_data *data, int id)
{
	set_dead(data, id);
	printf("il a bien vu le status dead\n");
}

void	philo_get_dead(t_data *data, pthread_t *master)
{
	int	i;

	i = 0;
	while (data->stop_sumulation == true)
	{
		if (get_time() > (data->philos[i].time_last_eat
			+ (data->time_to_die) * 1000))
			set_dead(data, i); // faire une fonction pour quil dead
		i = (i + 1) % data->nb_philo;
		usleep(500);
	}
	// faire en sorte que le moniteur regarde s'il y a des status dead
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
	set_eating(data, philo->id - 1);
	pthread_mutex_unlock(philo->left);
	pthread_mutex_unlock(philo->right);
	// philo->time_last_eat = get_time();
	usleep(data->time_to_eat * 1000);
}

void	philo_sleep_and_think(t_data *data, t_philo *philo)
{
	// en attendant que les autres philo mange
	set_sleeping(data, philo->id - 1);
	usleep(data->time_to_sleep * 1000);
	
	// if ()
	// set_thinking(data, philo->id - 1);
}

void *thread_routine(void *philosopher)
{
	// int	i;
	t_philo *philo;

	philo = philosopher;
	// philo->data->start_time = get_time();
	// s'incroniser tout les philos
	// i = 0;

	while (philo->data->stop_sumulation == true)// continuer a boucler temps qu'un philo meurt pas ?
	{
		printf("je suis le philo numero %d\n", philo->id);
		if (philo->status == IS_DEAD)
			print_test(philo->data, philo->id);
		philo_eat(philo->data, philo); // mettre le temps manger a 0
		philo_sleep_and_think(philo->data, philo); // faire dormir tout de suite apres
		// i++;
		// usleep(1000);
	}
}
