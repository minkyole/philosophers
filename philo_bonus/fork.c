/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fork.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/13 15:45:45 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/13 15:45:47 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

int	fork_error_exit(t_philo_set *philo_set, int i)
{
	int	j;

	j = -1;
	while (++j < i)
		kill(philo_set->pid[i], SIGKILL);
	printf("start_error\n");
	return (1);
}

int	philosopher_monitor_fork_start(t_philo_set *philo_set, int i)
{
	philo_set->pid[i] = fork ();
	if (philo_set->pid[i] == -1)
		return (fork_error_exit(philo_set, i));
	if (philo_set->pid[i] == 0)
	{
		monitor_routine(philo_set);
		exit (0);
	}
	return (0);
}

int	philosopher_philo_fork_start(t_philo_set *philo_set, int i)
{
	t_philo_set	*cpy_set;
	pthread_t	monitor;

	philo_set->id = i + 1;
	philo_set->pid[i] = fork ();
	if (philo_set->pid[i] == -1)
		return (1);
	if (philo_set->pid[i] == 0)
	{
		cpy_set = malloc(sizeof(t_philo_set));
		if (cpy_set == NULL)
			return (1);
		memcpy(cpy_set, philo_set, sizeof(t_philo_set));
		if (pthread_create(&monitor, NULL, thread_monitor, cpy_set) != 0)
		{
			free (cpy_set);
			return (1);
		}
		pthread_detach(monitor);
		start_routine(philo_set);
		exit (0);
	}
	return (0);
}

int	philosophers_fork_start(t_philo_set *philo_set, int i)
{
	while (++i < philo_set->num)
		if (philosopher_philo_fork_start(philo_set, i) == 1)
			return (fork_error_exit(philo_set, i));
	if (philo_set->full_eat_philo != -1)
		if (philosopher_monitor_fork_start(philo_set, i) == 1)
			return (fork_error_exit(philo_set, i));
	return (0);
}
