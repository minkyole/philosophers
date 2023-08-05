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
		printf("%lld %lld has taken a fork\n", \
		ms_calc(philo_set, -1), philo_cpy->id);
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + PRINTF_MUTEX]);
		if (pthread_create(&philosophers[i], NULL, start_routine, philo_cpy))
			return (1);
	}
	return (0);
}

int	monitor_thread_start(t_philo_set *philo_set, pthread_t *monitor)
{
	pthread_mutex_lock(&philo_set->mutex[philo_set->num + START_PHILO_MUTEX]);
	if (pthread_create(monitor, NULL, monitor_routine, philo_set) != 0)
		return (1);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + START_PHILO_MUTEX]);
	return (0);
}

int	setting_thread(t_philo_set *philo_set, pthread_t *philosophers)
{
	int			i;
	pthread_t	monitor;

	printf("end2 : %d\n", *philo_set->end);
	gettimeofday(&philo_set->start_tv, NULL);
	printf("end3 : %d\n", *philo_set->end);
	set_eat_time(philo_set, -1);
	printf("end4 : %d\n", *philo_set->end);
	monitor_thread_start(philo_set, &monitor);
	printf("end5 : %d\n", *philo_set->end);
	philosophers_thread_start(philo_set, philosophers);
	pthread_join(monitor, NULL);
	i = -1;
	while (++i < philo_set->num)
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

	if (philo_malloc(&philo_set, &philosophers))
		return (1);
	if (philo_init(argc, argv, philo_set))
		return (1);
	printf("end : %d\n", *philo_set->end);
	if (setting_thread(philo_set, philosophers) != 0)
		return (1);
	return (0);
}
