/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eating.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/05 15:54:14 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/05 15:54:15 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	only_one_philo_eating(t_philo_set *philo_set, \
long long left, long long right)
{
	while (1)
	{
		pthread_mutex_lock(&philo_set->mutex[philo_set->num + END_MUTEX]);
		if (*philo_set->end)
		{
			if (philo_set->id % 2 == 1)
				pthread_mutex_unlock(&philo_set->mutex[left]);
			else
				pthread_mutex_unlock(&philo_set->mutex[right]);
			pthread_mutex_unlock(&philo_set->mutex[philo_set->num + \
			END_MUTEX]);
			return (1);
		}
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + END_MUTEX]);
	}
	return (0);
}

int	check_simulation_end(t_philo_set *philo_set, \
long long left, long long right)
{
	pthread_mutex_lock(&philo_set->mutex[philo_set->num + END_MUTEX]);
	if (*philo_set->end)
	{
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + END_MUTEX]);
		pthread_mutex_unlock(&philo_set->mutex[right]);
		pthread_mutex_unlock(&philo_set->mutex[left]);
		return (1);
	}
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + END_MUTEX]);
	return (0);
}

int	print_eating(t_philo_set *philo_set, long long left, long long right)
{
	pthread_mutex_lock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
	if (check_simulation_end(philo_set, left, right) == 1)
	{
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
		return (1);
	}
	printf("%lld %lld is eating\n", ms_calc(philo_set, -1), philo_set->id);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
	return (0);
}

void	philo_usleep(t_philo_set *philo_set, long long usleep_time, \
struct timeval start_time)
{
	long long	split_usleep_time;

	split_usleep_time = (usleep_time * 1000) / 10;
	while (ms_calc2(start_time, philo_set->current_tv) < (usleep_time * 1000))
	{
		usleep(split_usleep_time);
		if (split_usleep_time < 100)
			split_usleep_time = 100;
		else
			split_usleep_time = split_usleep_time / 2;
		pthread_mutex_lock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
		gettimeofday(&philo_set->current_tv, NULL);
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
	}
}

long long	ms_calc2(struct timeval start_time, struct timeval current_time)
{
	long long	start_time_ms;
	long long	current_time_ms;

	start_time_ms = start_time.tv_sec * 1000000 + start_time.tv_usec;
	current_time_ms = current_time.tv_sec * 1000000 + current_time.tv_usec;
	return (current_time_ms - start_time_ms);
}
