/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers_util.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/29 21:21:08 by minkyole          #+#    #+#             */
/*   Updated: 2023/07/29 21:21:10 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

long long	ft_atoi(char *str)
{
	long long	num;
	int			plus;

	plus = 1;
	num = 0;
	while ((*str >= 9 && *str <= 13) || *str == 32)
		str++;
	if (*str == '+' || *str == '-')
	{
		if (*str == '-')
			plus = plus * -1;
		str++;
	}
	if (!(*str >= '0' && *str <= '9'))
		return (2147483648);
	while (*str >= '0' && *str <= '9')
	{
		num = ((num * 10) + (*str - '0'));
		if ((plus == 1 && num > 2147483647) || num > 2147483648)
			return (num);
		str++;
	}
	if (*str != '\0')
		return (2147483648);
	return (num * plus);
}

long long	ms_calc(t_philo_set *philo_set, int flag)
{
	long long	start_time;
	long long	current_time;

	pthread_mutex_lock(&philo_set->mutex[philo_set->num + EAT_MUTEX]);
	if (flag == -1)
	{
		start_time = philo_set->start_tv.tv_sec * 1000000 + \
		philo_set->start_tv.tv_usec;
		current_time = philo_set->current_tv.tv_sec * 1000000 + \
		philo_set->current_tv.tv_usec;
	}
	else
	{
		start_time = philo_set->eat_tv[flag].tv_sec * 1000000 + \
		philo_set->eat_tv[flag].tv_usec;
		current_time = philo_set->current_tv.tv_sec * 1000000 + \
		philo_set->current_tv.tv_usec;
	}
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + EAT_MUTEX]);
	return ((current_time - start_time) / 1000);
}

long long	ms_calc2(struct timeval start_time, struct timeval current_time)
{
	long long start_time_ms;
	long long current_time_ms;

	start_time_ms = start_time.tv_sec * 1000000 + start_time.tv_usec;
	current_time_ms = current_time.tv_sec * 1000000 + current_time.tv_usec;
	return (current_time_ms - start_time_ms);
}

void	check_start_philo(t_philo_set *philo_set)
{
	pthread_mutex_lock(&philo_set->mutex[philo_set->num + \
	START_PHILO_MUTEX]);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + \
	START_PHILO_MUTEX]);
}

void	set_eat_time(t_philo_set *philo_set, int flag)
{
	int	i;

	i = -1;
	if (flag == -1)
	{
		while (++i < philo_set->num)
			philo_set->eat_tv[i] = philo_set->start_tv;
	}
	else
	{
		pthread_mutex_lock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
		gettimeofday(&philo_set->current_tv, NULL);
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
		pthread_mutex_lock(&philo_set->mutex[philo_set->num + EAT_MUTEX]);
		philo_set->eat_tv[flag - 1] = philo_set->current_tv;
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + EAT_MUTEX]);
	}
}

void	philo_usleep(t_philo_set *philo_set, long long usleep_time, \
struct timeval start_time)
{
	long long split_usleep_time;

	split_usleep_time = (usleep_time * 1000) / 10;
	while(ms_calc2(start_time, philo_set->current_tv) < (usleep_time * 1000))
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
