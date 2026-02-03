/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 23:18:19 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/06 05:36:29 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <pthread.h>
#include <sys/time.h>

// 	_Atomic	int		nb_meals; atomic = tout le monde peut la voir
//enumeration
typedef enum e_status
{
	IS_EATING,
	IS_DEAD,
	IS_THINKING,
	IS_SLEEPING
}			t_status;

typedef struct s_data	t_data;

typedef struct s_philo
{
	int				id;
	pthread_t		thread;
	pthread_mutex_t left;
	pthread_mutex_t right;
	int				nb_meals;
	int				time_last_eat;
}					t_philo;

typedef struct s_data
{
	int				nb_philo;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				nb_must_eat;
	pthread_t		monitor;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
	t_philo			*philosophers;
}					t_data;


int				main(int ac, char *av[]);
void			init_data(t_data *data, char *av[]);
void			error_format(void);
int				ft_atoi_safe(const char *str, int *res);
int				check_data(char *av);
void			*thread_routine(void *philosopher);
void			philo_sleep_and_think(t_data *data);
void			philo_eat(t_data *data, t_philo philo);
void			philo_fork(t_data *data, t_philo philo);
