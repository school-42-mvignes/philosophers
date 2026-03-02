/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   processus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 23:18:14 by mvignes           #+#    #+#             */
/*   Updated: 2026/03/02 23:23:00 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo_bonus.h"

static void	*meal_watcher(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	i = 0;
	while (i < data->nb_philo)
	{
		sem_wait(data->meal_done_sem);
		i++;
	}
	sem_post(data->dead_sem);
	return (NULL);
}

static void	kill_all(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philo)
	{
		kill(data->philos[i].pid, SIGKILL);
		i++;
	}
	i = 0;
	while (i < data->nb_philo)
	{
		waitpid(data->philos[i].pid, NULL, 0);
		i++;
	}
}

static int	status_watcher(t_data *data, bool has_watcher)
{
	int	result;

	result = 0;
	sem_wait(data->dead_sem);
	result = has_watcher;
	sem_post(data->dead_sem);
	return (result);
}

void	wait_end(t_data *data)
{
	pthread_t	watcher;
	int			i;
	bool		has_watcher;

	has_watcher = false;
	if (pthread_create(&watcher, NULL, meal_watcher, data) == 0)
		has_watcher = true;
	if (status_watcher(data, has_watcher))
	{
		i = 0;
		while (i < data->nb_philo)
		{
			sem_post(data->meal_done_sem);
			i++;
		}
		pthread_join(watcher, NULL);
	}
	kill_all(data);
}

int	start_processes(t_data *data)
{
	int		i;
	pid_t	pid;

	i = 0;
	data->start_time = get_time();
	while (i < data->nb_philo)
	{
		data->philos[i].time_last_eat = data->start_time;
		pid = fork();
		if (pid < 0)
			return (1);
		if (pid == 0)
		{
			philo_process(&data->philos[i]);
			exit(0);
		}
		data->philos[i].pid = pid;
		i++;
	}
	return (0);
}
