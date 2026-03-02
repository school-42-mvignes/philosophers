/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 23:18:19 by mvignes           #+#    #+#             */
/*   Updated: 2026/03/02 23:23:30 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_BONUS_H
# define PHILO_BONUS_H

# include <sys/stat.h>
# include <fcntl.h>
# include <limits.h>
# include <pthread.h>
# include <semaphore.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <sys/wait.h>
# include <unistd.h>

# define SEM_FORKS "/philo_bonus_forks"
# define SEM_PRINT "/philo_bonus_print"
# define SEM_DEAD "/philo_bonus_dead"
# define SEM_MEAL_DONE "/philo_bonus_meal_done"
# define SEM_MEAL "/meal_"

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
	pid_t				pid;
	int					nb_meals;
	long				time_last_eat;
	long				start_time;
	sem_t				*meal_sem;
	char				meal_sem_name[16];
	pthread_t			monitor;
	t_data				*data;
}						t_philo;

typedef struct s_data
{
	bool				stop_sumulation;
	int					nb_philo;
	long				time_to_die;
	long				time_to_eat;
	long				time_to_sleep;
	int					nb_must_eat;
	long				start_time;
	sem_t				*forks;
	sem_t				*print_sem;
	sem_t				*dead_sem;
	sem_t				*meal_done_sem;
	t_philo				*philos;
}						t_data;

int						main(int ac, char *av[]);
int						init_data(t_data *data, char *av[]);
int						init_semaphores(t_data *data);
int						init_philo(t_data *data);
int						start_processes(t_data *data);
void					wait_end(t_data *data);

void					print_status(t_data *data, t_philo *philo, int status);
void					philo_process(t_philo *philo);
int						condition_routine(t_data *data, t_philo *philo);
void					*monitor_routine(void *arg);
long					get_time(void);

void					close_all(t_data *data, int nb_created);
void					error_format(void);
int						ft_atoi_safe(const char *str, int *res);
int						check_data(char *av);
bool					is_alive(t_data *data, t_philo *philo);
void					ft_itoa_sem(char *dest, int n);
void					ft_usleep(t_data *data, long time_in_ms);
void					*ft_memcpy(void *dest, const void *src, size_t n);

#endif
