/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_thread_util2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/08 22:49:18 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/08 22:49:20 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	print_fork(t_philo_set *philo_set)
{
	pthread_mutex_lock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
	if (gettimeofday(&philo_set->current_tv, NULL) == -1)
		return (1);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
	pthread_mutex_lock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
	pthread_mutex_lock(&philo_set->mutex[philo_set->num + END_MUTEX]);
	if (*philo_set->end == 1)
	{
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + END_MUTEX]);
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
		return (1);
	}
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + END_MUTEX]);
	printf("%lld %lld has taken a fork\n", \
	ms_calc(philo_set, -1), philo_set->id);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
	return (0);
}

int	fork_pick(t_philo_set *philo_set, long long fork)
{
	pthread_mutex_lock(&philo_set->mutex[fork]);
	philo_set->fork[fork] = 1;
	return (0);
}

int	fork_unpick(t_philo_set *philo_set, long long fork)
{
	philo_set->fork[fork] = 0;
	pthread_mutex_unlock(&philo_set->mutex[fork]);
	return (0);
}

int	fork_take(t_philo_set *philo_set, long long left, long long right)
{
	if (philo_set->num == 1)
		only_one_philo_eating(philo_set, left);
	if (philo_set->id % 2 == 1)
		fork_pick(philo_set, left);
	else
		fork_pick(philo_set, right);
	if (print_fork(philo_set))
	{
		if (philo_set->id % 2 == 1)
			fork_unpick(philo_set, left);
		else
			fork_unpick(philo_set, right);
		return (1);
	}
	if (philo_set->id % 2 == 1)
		fork_pick(philo_set, right);
	else
		fork_pick(philo_set, left);
	return (0);
}
