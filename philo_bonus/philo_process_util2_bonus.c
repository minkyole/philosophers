/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_process_util2_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/09 21:16:42 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/09 21:16:44 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

int	print_fork(t_philo_set *philo_set)
{
	sem_wait(philo_set->semapore_tv);
	gettimeofday(&philo_set->current_tv, NULL);
	sem_post(philo_set->semapore_tv);
	sem_wait(philo_set->semapore_print);
	if (ms_calc(philo_set, 0) >= philo_set->time_to_die)
	{
		printf("%lld %lld die\n", ms_calc(philo_set, -1), philo_set->id);
		return (1);
	}
	printf("%lld %lld has taken a fork\n", ms_calc(philo_set, -1), philo_set->id);
	sem_post(philo_set->semapore_print);
	return (0);
}

int	eat(t_philo_set *philo_set, long long eat_num)
{
	if (print_fork(philo_set))
		return (1);
	sem_wait(philo_set->semapore_print);
	philo_set->eat_tv = philo_set->current_tv;
	printf("%lld %lld is eating\n", ms_calc(philo_set, -1), philo_set->id);
	sem_post(philo_set->semapore_print);
	if (philo_set->full_eat_philo != -1 && philo_set->full_eat_philo <= eat_num)
	{
		printf("eat_post_sem full\n");
		sem_post(philo_set->semapore_full);
	}
	philo_usleep(philo_set, philo_set->time_to_eat, philo_set->current_tv);
	return (0);
}
