/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers_setting.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/05 15:37:51 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/05 15:37:55 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	free_philo_set(t_philo_set *philo_set, int flag)
{
	free(philo_set->mutex);
	if (flag == 1)
		return (1);
	free(philo_set->fork);
	if (flag == 2)
		return (1);
	free(philo_set->full_eat_check);
	if (flag == 3)
		return (1);
	free(philo_set->eat_tv);
	if (flag == 4)
		return (1);
	free(philo_set->end);
	return (1);
}

int	philo_malloc(t_philo_set *philo_set)
{
	(philo_set->mutex = malloc(sizeof(pthread_mutex_t) * \
	(philo_set->num + 5)));
	if (philo_set->mutex == NULL)
		return (1);
	philo_set->fork = malloc(sizeof(int) * philo_set->num);
	if (philo_set->fork == NULL)
		return (free_philo_set(philo_set, 1));
	philo_set->full_eat_check = malloc(sizeof(int) * philo_set->num);
	if (philo_set->full_eat_check == NULL)
		return (free_philo_set(philo_set, 2));
	philo_set->eat_tv = malloc(sizeof(struct timeval) * philo_set->num);
	if (philo_set->eat_tv == NULL)
		return (free_philo_set(philo_set, 3));
	philo_set->end = malloc(sizeof(int));
	if (philo_set->end == NULL)
		return (free_philo_set(philo_set, 4));
	philo_set->start = malloc(sizeof(int));
	if (philo_set->start == NULL)
		return (free_philo_set(philo_set, 5));
	return (0);
}

int	philo_atoi(char **argv, t_philo_set *philo_set, int argc)
{
	philo_set->num = ft_atoi(argv[1]);
	philo_set->time_to_die = ft_atoi(argv[2]);
	philo_set->time_to_eat = ft_atoi(argv[3]);
	philo_set->time_to_sleep = ft_atoi(argv[4]);
	if (philo_set->num < 1 || philo_set->time_to_die < 0 || \
	philo_set->time_to_eat < 0 || philo_set->time_to_sleep < 0 || \
	philo_set->num > 2147483647 || philo_set->time_to_die > 2147483647 || \
	philo_set->time_to_eat > 2147483647 || philo_set->time_to_sleep > \
	2147483647)
	{
		write(2, "input error\n", 12);
		return (1);
	}
	if (argc == 6)
	{
		philo_set->full_eat_philo = ft_atoi(argv[5]);
		if (philo_set->full_eat_philo < 0 || philo_set->full_eat_philo > \
		2147483647)
			return (1);
	}
	else
		philo_set->full_eat_philo = -1;
	return (0);
}

int	philo_init(int argc, char **argv, t_philo_set *philo_set)
{
	int	i;

	i = -1;
	if (argc < 5 || argc > 6)
	{
		write(2, "input error\n", 12);
		return (1);
	}
	if (philo_atoi(argv, philo_set, argc) == 1)
		return (1);
	if (philo_malloc(philo_set) == 1)
		return (1);
	*philo_set->end = 0;
	*philo_set->start = 0;
	while (++i < philo_set->num + 5)
	{
		if (pthread_mutex_init(&philo_set->mutex[i], NULL) != 0)
			return (1);
		if (i < philo_set->num)
		{
			philo_set->fork[i] = 0;
			philo_set->full_eat_check[i] = 0;
		}
	}
	return (0);
}
