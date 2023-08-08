/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/01 21:39:44 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/01 21:39:47 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	eat(t_philo_set *philo_set, long long eat_num, \
long long left, long long right)
{
	if (print_fork(philo_set))
		return (1);
	set_eat_time(philo_set, philo_set->id);
	if (philo_set->full_eat_philo != -1)
	{
		pthread_mutex_lock(&philo_set->mutex[philo_set->num + FULL_MUTEX]);
		if (philo_set->full_eat_check[philo_set->id - 1] == 0 && \
		philo_set->full_eat_philo <= eat_num)
			philo_set->full_eat_check[philo_set->id - 1] = 1;
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + FULL_MUTEX]);
	}
	if (print_eating(philo_set, left, right))
		return (1);
	philo_usleep(philo_set, philo_set->time_to_eat, philo_set->current_tv);
	return (0);
}

int	check_all_philosophers_full_eat(t_philo_set *philo_set)
{
	int	i;

	i = -1;
	if (philo_set->full_eat_philo == -1)
		return (0);
	pthread_mutex_lock(&philo_set->mutex[philo_set->num + FULL_MUTEX]);
	while (++i < philo_set->num)
	{
		if (philo_set->full_eat_check[i] == 0)
		{
			pthread_mutex_unlock(&philo_set->mutex[philo_set->num + \
			FULL_MUTEX]);
			return (0);
		}
	}
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + FULL_MUTEX]);
	pthread_mutex_lock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
	printf("full_eat check\n");
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
	return (1);
}

int	check_philosophers(t_philo_set *philo_set)
{
	long long	i;

	i = -1;
	while (++i < philo_set->num)
	{
		pthread_mutex_lock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
		gettimeofday(&philo_set->current_tv, NULL);
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
		if (ms_calc(philo_set, i) >= philo_set->time_to_die)
		{
			pthread_mutex_lock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
			gettimeofday(&philo_set->current_tv, NULL);
			pthread_mutex_unlock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
			pthread_mutex_lock(&philo_set->mutex[philo_set->num + \
			PRINTF_MUTEX]);
			printf("%lld %lld died\n", ms_calc(philo_set, -1), i + 1);
			pthread_mutex_unlock(&philo_set->mutex[philo_set->num + \
			PRINTF_MUTEX]);
			return (1);
		}
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_philo_set	*philo_set;

	philo_set = arg;
	while (1)
	{
		if (check_philosophers(philo_set) == 1)
		{
			pthread_mutex_lock(&philo_set->mutex[philo_set->num + END_MUTEX]);
			*philo_set->end = 1;
			pthread_mutex_unlock(&philo_set->mutex[philo_set->num + END_MUTEX]);
			break ;
		}
		usleep(100);
		if (check_all_philosophers_full_eat(philo_set) == 1)
		{
			pthread_mutex_lock(&philo_set->mutex[philo_set->num + END_MUTEX]);
			*philo_set->end = 1;
			pthread_mutex_unlock(&philo_set->mutex[philo_set->num + END_MUTEX]);
			break ;
		}
		usleep(100);
	}
	return (0);
}
