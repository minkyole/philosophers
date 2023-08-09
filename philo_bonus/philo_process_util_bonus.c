/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_process_util_bonus.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/09 21:16:49 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/09 21:16:52 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

void	only_one_philo_eating(t_philo_set *philo_set)
{
	while (1)
	{
		sem_wait(philo_set->semapore_tv);
		gettimeofday(&philo_set->current_tv, NULL);
		sem_post(philo_set->semapore_tv);
		sem_wait(philo_set->semapore_print);
		if (ms_calc(philo_set, 0) >= philo_set->time_to_die)
		{
			printf("%lld %lld die\n", ms_calc(philo_set, -1), philo_set->id);
			sem_post(philo_set->semapore_print);
			sem_post(philo_set->semapore_fork);
			return ;
		}
		sem_post(philo_set->semapore_print);
	}
}

void	philo_usleep(t_philo_set *philo_set, long long usleep_time, \
struct timeval start_time)
{
	long long	split_usleep_time;

	split_usleep_time = (usleep_time * 1000) / 10;
	while (ms_calc2(start_time, philo_set->current_tv) < (usleep_time * 1000))
	{
		usleep(split_usleep_time);
		if (split_usleep_time < 10)
			split_usleep_time = 10;
		else
			split_usleep_time = split_usleep_time / 2;
		sem_wait(philo_set->semapore_tv);
		gettimeofday(&philo_set->current_tv, NULL);
		sem_post(philo_set->semapore_tv);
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
