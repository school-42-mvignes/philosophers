/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 05:14:50 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/26 20:34:54 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static int	parse_number(const char *str, int i, int sign, int *res)
{
	int	result;
	int	digit;

	result = 0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		digit = str[i] - '0';
		if (sign == 1)
		{
			if (result > INT_MAX / 10 || (result == INT_MAX / 10
					&& digit > INT_MAX % 10))
				return (-1);
		}
		else
		{
			if (result > -(INT_MIN / 10) || (result == -(INT_MIN / 10)
					&& digit > -(INT_MIN % 10)))
				return (-1);
		}
		result = result * 10 + digit;
		i++;
	}
	*res = result * sign;
	return (0);
}

int	ft_atoi_safe(const char *str, int *res)
{
	int	i;
	int	sign;

	i = 0;
	sign = 1;
	while (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	return (parse_number(str, i, sign, res));
}

int	check_data(char *av)
{
	int	i;
	int	res;

	i = 0;
	while (av[i])
	{
		if ((av[i] < '0' || av[i] > '9') && av[i] != '+' && av[i] != 32
			&& (av[i] < 9 || av[i] > 13))
			write(2, "Error : There is a problem with the arguments given\n",
				52);
		i++;
	}
	if (ft_atoi_safe(av, &res) == -1)
	{
		write(2, "Error : overflow ou format invalide\n", 36);
		write(2, "Error : There is a problem with the arguments given\n", 52);
	}
	if (res <= 0)
	{
		write(2, "Error : value must be strictly positive\n", 40);
		write(2, "Error : There is a problem with the arguments given\n", 52);
	}
	return (res);
}

void	ft_usleep(t_data *data, long time_in_ms)
{
	long	start_time;

	(void)data;
	start_time = get_time();
	while (1)
	{
		if (get_time() - start_time >= time_in_ms)
			break ;
		if (get_time() - start_time < time_in_ms - 20)
			usleep(1000);
		else if (get_time() - start_time < time_in_ms - 1)
			usleep(100);
		else
			while (get_time() - start_time < time_in_ms)
				;
	}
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
