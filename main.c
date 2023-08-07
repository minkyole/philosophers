/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/29 09:37:41 by minkyole          #+#    #+#             */
/*   Updated: 2023/07/29 09:37:43 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	philosophers_thread_start(t_philo_set *philo_set, pthread_t *philosophers)
{
	int			i;
	t_philo_set	*philo_cpy;

	i = -1;
	while (++i < philo_set->num)
	{
		philo_cpy = malloc(sizeof(t_philo_set));
		if (philo_cpy == NULL)
			return (1);
		memcpy(philo_cpy, philo_set, sizeof(t_philo_set));
		philo_cpy->id = i + 1;
		pthread_mutex_lock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
		gettimeofday(&philo_set->current_tv, NULL);
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
		pthread_mutex_lock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
		pthread_mutex_lock(&philo_set->mutex[philo_set->num + END_MUTEX]);
		if (*philo_set->end == 1)
		{
			pthread_mutex_unlock(&philo_set->mutex[philo_set->num + END_MUTEX]);	
			pthread_mutex_unlock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
			return (i);
		}
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + END_MUTEX]);
		printf("%lld %lld has taken a fork\n", \
		ms_calc(philo_set, -1), philo_cpy->id);
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
		if (pthread_create(&philosophers[i], NULL, start_routine, philo_cpy))
			return (-1);
	}
	*philo_set->start = 1;
	// pthread_mutex_unlock(&philo_set->mutex[philo_set->num + START_PHILO_MUTEX]);
	return (i);
}

int	monitor_thread_start(t_philo_set *philo_set, pthread_t *monitor)
{
	// pthread_mutex_lock(&philo_set->mutex[philo_set->num + START_PHILO_MUTEX]);
	if (pthread_create(monitor, NULL, monitor_routine, philo_set) != 0)
		return (1);
	return (0);
}

int	setting_thread(t_philo_set *philo_set, pthread_t *philosophers)
{
	int			i;
	int			thread_create;
	pthread_t	monitor;

	gettimeofday(&philo_set->start_tv, NULL);
	set_eat_time(philo_set, -1);
	monitor_thread_start(philo_set, &monitor);
	thread_create = philosophers_thread_start(philo_set, philosophers);
	pthread_join(monitor, NULL);
	i = -1;
	while (++i < thread_create)
		pthread_join(philosophers[i], NULL);
	i = -1;
	while (++i < philo_set->num + 6)
		pthread_mutex_destroy(&philo_set->mutex[i]);
	return (0);
}

int	main(int argc, char **argv)
{
	t_philo_set	*philo_set;
	pthread_t	*philosophers;

	philo_set = malloc(sizeof(t_philo_set));
	if (philo_set == NULL)
		return (1);
	if (philo_init(argc, argv, philo_set))
		return (1);
	philosophers = malloc(sizeof(pthread_t) * (philo_set)->num);
	if (philosophers == NULL)
		return (1);
	if (setting_thread(philo_set, philosophers) != 0)
		return (1);
	return (0);
}
