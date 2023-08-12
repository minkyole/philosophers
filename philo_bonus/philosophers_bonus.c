/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/09 21:16:55 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/09 21:17:02 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

int	is_thinking(t_philo_set *philo_set)
{
	sem_wait(philo_set->semapore_tv);
	gettimeofday(&philo_set->current_tv, NULL);
	sem_post(philo_set->semapore_tv);
	sem_wait(philo_set->eattv_sem[philo_set->id - 1]);
	if (*philo_set->end == 1)
	{
		sem_post(philo_set->eattv_sem[philo_set->id - 1]);
		return (1);
	}
	sem_post(philo_set->eattv_sem[philo_set->id - 1]);
	sem_wait(philo_set->semapore_print);
	printf("%lld %lld is thinking\n", ms_calc(philo_set, -1), philo_set->id);
	sem_post(philo_set->semapore_print);
	usleep(100);
	return (0);
}

int	fork_take(t_philo_set *philo_set)
{
	sem_wait(philo_set->semapore_fork);
	if (print_fork(philo_set) == 1)
		return (1);
	if (philo_set->num == 1)
	{
		only_one_philo_eating(philo_set);
		return (1);
	}
	sem_wait(philo_set->semapore_fork);
	return (0);
}

int	is_eating(t_philo_set *philo_set, long long eat_num)
{
	if (fork_take(philo_set))
		return (1);
	if (eat(philo_set, eat_num))
	{
		sem_post(philo_set->semapore_fork);
		sem_post(philo_set->semapore_fork);
		return (1);
	}
	sem_post(philo_set->semapore_fork);
	sem_post(philo_set->semapore_fork);
	return (0);
}

int	is_sleeping(t_philo_set *philo_set)
{
	sem_wait(philo_set->semapore_tv);
	gettimeofday(&philo_set->current_tv, NULL);
	sem_post(philo_set->semapore_tv);
	sem_wait(philo_set->eattv_sem[philo_set->id - 1]);
	if (*philo_set->end == 1)
	{
		sem_post(philo_set->eattv_sem[philo_set->id - 1]);
		return (1);
	}
	sem_post(philo_set->eattv_sem[philo_set->id - 1]);
	sem_wait(philo_set->semapore_print);
	printf("%lld %lld is sleeping\n", ms_calc(philo_set, -1), philo_set->id);
	sem_post(philo_set->semapore_print);
	philo_usleep(philo_set, philo_set->time_to_sleep, philo_set->current_tv);
	return (0);
}

void	*start_routine(t_philo_set *philo_set)
{
	long long	eat_num;

	eat_num = 0;
	sem_wait(philo_set->semapore_full);
	sem_wait(philo_set->semapore_start);
	sem_post(philo_set->semapore_start);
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
	free (philo_set);
	return (NULL);
}
