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

int	thread_set_print(t_philo_set *philo_set, t_philo_set *philo_cpy, int i)
{
	pthread_mutex_lock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
	if (gettimeofday(&philo_set->current_tv, NULL) == -1)
		return (i);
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
	return (0);
}

int	philosophers_thread_start(t_philo_set *philo_set, pthread_t *philosophers)
{
	int			i;
	t_philo_set	*philo_cpy;

	i = -1;
	while (++i < philo_set->num)
	{
		philo_cpy = malloc(sizeof(t_philo_set));
		if (philo_cpy == NULL)
			return (i);
		memcpy(philo_cpy, philo_set, sizeof(t_philo_set));
		philo_cpy->id = i + 1;
		if (thread_set_print(philo_set, philo_cpy, i))
			return (i);
		if (pthread_create(&philosophers[i], NULL, start_routine, philo_cpy))
			return (i);
	}
	*philo_set->start = 1;
	return (i);
}

int	monitor_thread_start(t_philo_set *philo_set, pthread_t *monitor)
{
	if (pthread_create(monitor, NULL, monitor_routine, philo_set) != 0)
		return (-1);
	return (0);
}

int	setting_thread(t_philo_set *philo_set, pthread_t *philosophers)
{
	int			i;
	int			thread_create;
	pthread_t	monitor;

	if (gettimeofday(&philo_set->start_tv, NULL) == -1)
		return (1);
	set_eat_time(philo_set, -1);
	if (monitor_thread_start(philo_set, &monitor) == -1)
		return (1);
	thread_create = philosophers_thread_start(philo_set, philosophers);
	if (thread_create == -1)
		return (1);
	if (pthread_join(monitor, NULL) != 0)
		return (1);
	i = -1;
	while (++i < thread_create)
		if (pthread_join(philosophers[i], NULL) != 0)
			return (1);
	i = -1;
	while (++i < philo_set->num + 5)
		if (pthread_mutex_destroy(&philo_set->mutex[i]) != 0)
			return (1);
	return (0);
}

void free_all(t_philo_set **philo_set, pthread_t **philosophers)
{
	free((*philo_set)->mutex);
	free(*(philo_set->full_eat_check));
	free(*(philo_set->eat_tv));
	free(*(philo_set->end));
	free(*(philo_set->start));
	free(*philo_set);
	free(*philosophers);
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
	free_all(&philo_set, philosophers);
	return (0);
}
