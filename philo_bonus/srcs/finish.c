/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   finish.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 03:28:26 by mvignes           #+#    #+#             */
/*   Updated: 2026/03/02 21:18:55 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo_bonus.h"

void	ft_itoa_sem(char *dest, int n)
{
	int		len;
	int		tmp;
	char	buf[11];

	ft_memcpy(dest, "/meal_", 6);
	len = 0;
	tmp = n;
	if (tmp == 0)
		buf[len++] = '0';
	while (tmp > 0)
	{
		buf[len++] = (tmp % 10) + '0';
		tmp /= 10;
	}
	tmp = 0;
	while (tmp < len)
	{
		dest[6 + tmp] = buf[len - 1 - tmp];
		tmp++;
	}
	dest[6 + len] = '\0';
}

static void	close_philos_sems(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philo)
	{
		if (data->philos[i].meal_sem)
		{
			sem_close(data->philos[i].meal_sem);
			sem_unlink(data->philos[i].meal_sem_name);
		}
		i++;
	}
}

void	close_all(t_data *data, int nb_created)
{
	(void)nb_created;
	close_philos_sems(data);
	if (data->forks)
	{
		sem_close(data->forks);
		sem_unlink(SEM_FORKS);
	}
	if (data->print_sem)
	{
		sem_close(data->print_sem);
		sem_unlink(SEM_PRINT);
	}
	if (data->dead_sem)
	{
		sem_close(data->dead_sem);
		sem_unlink(SEM_DEAD);
	}
	if (data->meal_done_sem)
	{
		sem_close(data->meal_done_sem);
		sem_unlink(SEM_MEAL_DONE);
	}
	if (data->philos)
		free(data->philos);
}

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t				i;
	unsigned char		*tmp_dest;
	unsigned const char	*tmp_src;

	tmp_dest = (unsigned char *)dest;
	tmp_src = (unsigned char *)src;
	i = 0;
	if (!dest && !src)
		return (0);
	while (i < n)
	{
		tmp_dest[i] = tmp_src[i];
		i++;
	}
	return (dest);
}
