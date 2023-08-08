/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/01 21:37:49 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/01 21:37:50 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	is_thinking(t_philo_set *philo_set)
{
	pthread_mutex_lock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
	gettimeofday(&philo_set->current_tv, NULL);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
	pthread_mutex_lock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
	pthread_mutex_lock(&philo_set->mutex[philo_set->num + END_MUTEX]);
	if (*philo_set->end)
	{
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + END_MUTEX]);
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
		return (1);
	}
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + END_MUTEX]);
	printf("%lld %lld is thinking\n", ms_calc(philo_set, -1), philo_set->id);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
	usleep(100);
	return (0);
}

int	fork_take(t_philo_set *philo_set, long long left, long long right)
{
	if (philo_set->id % 2 == 1)
		pthread_mutex_lock(&philo_set->mutex[left]);
	else
		pthread_mutex_lock(&philo_set->mutex[right]);
	if (print_fork(philo_set))
	{
		if (philo_set->id % 2 == 1)
			pthread_mutex_unlock(&philo_set->mutex[left]);
		else
			pthread_mutex_unlock(&philo_set->mutex[right]);
		return (1);
	}
	if (philo_set->num == 1)
		only_one_philo_eating(philo_set, left, right);
	if (philo_set->id % 2 == 1)
		pthread_mutex_lock(&philo_set->mutex[right]);
	else
		pthread_mutex_lock(&philo_set->mutex[left]);
	return (0);
}

int	is_eating(t_philo_set *philo_set, long long eat_num)
{
	long long	left;
	long long	right;

	left = philo_set->id - 1;
	right = philo_set->id;
	if (philo_set->id == philo_set->num)
		right = 0;
	if (fork_take(philo_set, left, right))
		return (1);
	if (eat(philo_set, eat_num, left, right))
	{
		pthread_mutex_unlock(&philo_set->mutex[right]);
		pthread_mutex_unlock(&philo_set->mutex[left]);
		return (1);
	}
	pthread_mutex_unlock(&philo_set->mutex[right]);
	pthread_mutex_unlock(&philo_set->mutex[left]);
	return (0);
}

int	is_sleeping(t_philo_set *philo_set)
{
	pthread_mutex_lock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
	gettimeofday(&philo_set->current_tv, NULL);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
	pthread_mutex_lock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
	pthread_mutex_lock(&philo_set->mutex[philo_set->num + END_MUTEX]);
	if (*philo_set->end)
	{
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + END_MUTEX]);
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
		return (1);
	}
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + END_MUTEX]);
	printf("%lld %lld is sleeping\n", ms_calc(philo_set, -1), philo_set->id);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
	philo_usleep(philo_set, philo_set->time_to_sleep, philo_set->current_tv);
	return (0);
}

void	*start_routine(void *arg)
{
	t_philo_set	*philo_set;
	long long	eat_num;

	philo_set = arg;
	eat_num = 0;
	if (check_start_philo(philo_set) == 1)
		return (NULL);
	if (is_thinking(philo_set) == 1)
		return (NULL);
	if (philo_set->id % 2 == 0)
		usleep(philo_set->time_to_eat * 900);
	while (1)
	{
		++eat_num;
		if (is_eating(philo_set, eat_num) == 1)
			break ;
		if (is_sleeping(philo_set) == 1)
			break ;
		if (is_thinking(philo_set) == 1)
			break ;
	}
	free (arg);
	return (NULL);
}
