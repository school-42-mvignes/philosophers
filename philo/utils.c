/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 05:14:50 by mvignes           #+#    #+#             */
/*   Updated: 2026/02/14 23:37:54 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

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

void	error_format(void)
{
	write(2, "Error : There is a problem with the arguments given\n", 52);
	exit(1);
}

int	check_data(char *av)
{
	int	i;
	int	res;

	i = 0;
	while (av[i])
	{
		if ((av[i] < '0' || av[i] > '9') && av[i] != '+' && av[i] != '-'
			&& av[i] != 32 && (av[i] < 9 || av[i] > 13))
			error_format();
		i++;
	}
	if (ft_atoi_safe(av, &res) == -1)
	{
		write(2, "Error : overflow ou format invalide\n", 36);
		error_format();
	}
	if (res < 0)
	{
		write(2, "Error : negative value not allowed for this program\n", 52);
		error_format();
	}
	return (res);
}

/* void	smart_usleep(t_data *data, long time)
{
	long	start;

	start = get_time();
	while (!set_continue(data))
	{
		if (get_time() - start >= time)
			break ;
		usleep(500);
	}
} */

/* int	main(int ac, char *av[])
{
	int	value;
	(void)ac;
	if (ft_atoi_safe(av[1], &value) == -1)
	{
		write(2, "overflow ou format invalide\n", 28);
		return (1);
	}
	printf("value = %d\n", value);
	return (0);
} */
// 18446744073709551616
