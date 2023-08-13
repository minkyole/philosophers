/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/09 21:35:10 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/09 21:35:11 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

void	monitor_routine(t_philo_set *philo_set)
{
	int	i;

	i = -1;
	sem_wait(philo_set->semapore_start);
	sem_post(philo_set->semapore_start);
	usleep(1000);
	while (++i < philo_set->num)
		sem_wait(philo_set->semapore_full);
	i = -1;
	sem_wait(philo_set->semapore_print);
	while (++i < philo_set->num)
		sem_post(philo_set->semapore_full);
}

void	*thread_monitor(void *arg)
{
	long long	i;
	t_philo_set	*philo_set;

	i = -1;
	philo_set = (t_philo_set *) arg;
	while (1)
	{
		sem_wait(philo_set->semapore_tv);
		gettimeofday(&philo_set->current_tv, NULL);
		sem_post(philo_set->semapore_tv);
		if (ms_calc(philo_set, 1) >= philo_set->time_to_die)
		{
			sem_wait(philo_set->semapore_print);
			sem_wait(philo_set->eattv_sem[philo_set->id - 1]);
			printf("%lld %lld died\n", ms_calc(philo_set, -1), philo_set->id);
			*philo_set->end = 1;
			sem_post(philo_set->eattv_sem[philo_set->id - 1]);
			return (NULL);
		}
		usleep(500);
	}
	free (arg);
	return (NULL);
}
