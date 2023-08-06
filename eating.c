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
	set_eat_time(philo_set, philo_set->id);
	if (check_simulation_end(philo_set, left, right) == 1)
	{
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
		return (1);
	}
	printf("%lld %lld is eating\n", ms_calc(philo_set, -1), philo_set->id);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
	return (0);
}
