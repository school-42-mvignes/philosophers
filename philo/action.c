/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 05:35:00 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/06 05:37:51 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/* void	philo_fork(t_data *data, t_philo philo)
{
	int	i;

	i = 0;
	while (1)
	{
		if (data->philosophers[i].id % 2 == 0)
			// action avec fork de droite (lock le mutex)
		else
			// action avec fork de gauche (lock le mutex)
		// continuer la bouche temps que le philo n'a pas 2 forchettes (un peu faux en vrai)
	}
} */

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
	while (1)// continuer a boucler temps qu'un philo meurt pas ?
	{
		// philo_fork();// si un philo a 2 forchettes, le faire manger
		// philo_eat(); // mettre le temps manger a 0
		// philo_sleep_and_think(); faire dormir tout de suite apres
		printf("je suis le philo numero %d\n", philo->id);
		i++;
	}
	return(0);
}
