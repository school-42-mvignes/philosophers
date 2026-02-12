/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 05:35:00 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/12 01:26:50 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"


long	get_time(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

void	print_test(t_data *data, int i)
{
	set_dead(data, i);
	printf("il a bien vu le status dead\n");
}

void	philo_get_dead(t_data *data, pthread_t *master)
{
	int	i;

	i = 0;
	while (1)
	{
		if (get_time() > (data->philos[i].time_last_eat + data->time_to_die))
			set_dead(data, i); // faire une fonction pour quil dead
		i = (i + 1) % data->nb_philo;
		usleep(500);
	}
	// faire en sorte que le moniteur regarde s'il y a des status dead
}

void	philo_eat(t_data *data, t_philo philo)
{
	// mettre le compteur a 0
	// recrire quil a manger
}

void	philo_sleep_and_think(t_data *data)
{
	// en attendant que les autres philo mange
}

void *thread_routine(void *philosopher)
{
	int	i;
	t_philo *philo;

	philo = philosopher;
	// s'incroniser tout les philos
	i = 0;

	while (philo->data->stop_sumulation == true)// continuer a boucler temps qu'un philo meurt pas ?
	{
		if (philo->status == IS_DEAD)
			print_test(philo->data, philo->id);

		// philo_fork();// si un philo a 2 forchettes, le faire manger
		// philo_eat(); // mettre le temps manger a 0
		// philo_sleep_and_think(); faire dormir tout de suite apres
		printf("je suis le philo numero %d\n", philo->id);
		i++;
		usleep(1000);
	}
	return(0);
}
