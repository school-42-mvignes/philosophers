/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 23:18:19 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/18 23:28:58 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef enum e_status
{
	IS_INIT,
	IS_THINKING,
	IS_EATING,
	IS_SLEEPING,
	IS_DEAD,
	IS_FORK
}						t_status;

typedef struct s_data	t_data;

typedef struct s_philo
{
	int					id;
	pthread_t			thread;
	pthread_mutex_t		*left;
	pthread_mutex_t		*right;
	int					nb_meals;
	long				time_last_eat;
	long				start_time;
	t_status			status;
	t_data				*data;
	pthread_mutex_t		meal_mutex;
}						t_philo;

typedef struct s_monitor
{
	t_data				*data;
	int					min;
	int					max;
}						t_monitor;

typedef struct s_data
{
	bool				stop_sumulation;
	int					nb_philo;
	long				time_to_die;
	long				time_to_eat;
	long				time_to_sleep;
	int					nb_must_eat;
	long				start_time;
	pthread_t			monitors[3];
	t_monitor			monitor_args[3];
	pthread_t			monitor_eat;
	pthread_mutex_t		status_mutex;
	pthread_mutex_t		status_dead_mutex;
	pthread_mutex_t		set_time_mutex;
	pthread_mutex_t		start_mutex;
	pthread_mutex_t		*forks;
	pthread_mutex_t		print_mutex;
	t_philo				*philos;
}						t_data;

int						main(int ac, char *av[]);
int						init_data(t_data *data, char *av[]);
int						init_forks(t_data *data);
int						init_mutex(t_data *data);
int						init_philo(t_data *data);

void					print_satus(t_data *data, t_philo *philo, int status);
void					*thread_routine(void *philosopher);
void					*monitor_routine(void *arg);
void					*monitor_all_eat(void *arg);
bool					set_continue(t_data *data);
long					get_time(void);

void					close_all(t_data *data);
void					error_format(void);
int						ft_atoi_safe(const char *str, int *res);
int						check_data(char *av);
void					ft_usleep(t_data *data, long time_in_ms);

#endif
