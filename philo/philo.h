/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 23:18:19 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/15 18:04:45 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <pthread.h>
#include <stdbool.h>
#include <sys/time.h>

// 	_Atomic	int		nb_meals; atomic = tout le monde peut la voir
//enumeration
typedef enum e_status
{
	IS_INIT,
	IS_THINKING,
	IS_EATING,
	IS_SLEEPING,
	IS_DEAD,
	IS_STOP
}			t_status;

typedef struct s_data	t_data;

typedef struct s_philo
{
	int				id; // fait
	pthread_t		thread; // fait
	pthread_mutex_t *left; // fait
	pthread_mutex_t *right; // fait
	int				nb_meals; // fait
	long			time_last_eat; // fait
	t_status		status; // fait
	t_data			*data; // fait
}					t_philo;

typedef struct s_data
{
	bool			stop_sumulation; // fait
	int				nb_philo; // fait
	long			time_to_die; // fait
	long			time_to_eat; // fait
	long			time_to_sleep; // fait
	int				nb_must_eat; // fait
	long			start_time; // fait
	pthread_t		monitor; // fait
	pthread_mutex_t	*status_mutex; // fait
	pthread_mutex_t	*status_dead_mutex; // fait
	pthread_mutex_t	*set_time_mutex; // fait
	// pthread_mutex_t	*check_round_mutex; // fait
	pthread_mutex_t	*forks; // fait
	pthread_mutex_t	*print_mutex; // fait
	t_philo			*philos;
}					t_data;

// main/init
int				main(int ac, char *av[]);
int				init_data(t_data *data, char *av[]);
int				init_forks(t_data *data);
int				init_philo(t_data *data);

// action
void			*thread_routine(void *philosopher);
void			*philo_get_dead(void *arg);

// finish
void			close_all(t_data *data);

// monitor and time
long			get_time(void);
bool			set_continue(t_data *data);
int				is_dead(t_data *data, int i);

// status
void			set_fork(t_data *data, int id, bool i);
void			set_sleeping(t_data *data, int i);
void			set_eating(t_data *data, int i);
void			set_thinking(t_data *data, int i);
void			set_dead(t_data *data, int i);

// utils
void			error_format(void);
int				ft_atoi_safe(const char *str, int *res);
int				check_data(char *av);
void			ft_usleep(t_data *data, long time_in_ms);





