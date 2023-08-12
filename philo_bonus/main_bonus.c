/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/09 21:16:31 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/09 21:16:36 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

int	fork_error_exit(t_philo_set *philo_set, int i)
{
	int	j;

	j = -1;
	while (++j < i)
		kill(philo_set->pid[i], SIGKILL);
	printf("fork_error\n");
	return (1);
}

int	philosophers_fork_start(t_philo_set *philo_set, int i)
{
	t_philo_set *cpy_set;
	pthread_t	monitor;

	while (++i < philo_set->num)
	{
		philo_set->id = i + 1;
		philo_set->pid[i] = fork ();
		if (philo_set->pid[i] == -1)
			return (fork_error_exit(philo_set, i));
		if (philo_set->pid[i] == 0)
		{
			cpy_set = malloc (sizeof(t_philo_set));
			memcpy(cpy_set, philo_set, sizeof(t_philo_set));
			pthread_create(&monitor, NULL, thread_monitor, cpy_set);
			pthread_detach(monitor);
			start_routine(philo_set);
			exit (0);
		}
	}
	if (philo_set->full_eat_philo != -1)
	{
		philo_set->pid[i] = fork ();
		if (philo_set->pid[i] == -1)
			return (fork_error_exit(philo_set, i));
		if (philo_set->pid[i] == 0)
		{
			monitor_routine(philo_set);
			exit (0);
		}
	}
	return (0);
}

int	setting_process(t_philo_set *philo_set)
{
	sem_unlink("philo_bonus_fork");
	sem_unlink("philo_bonus_print");
	sem_unlink("philo_bonus_start");
	sem_unlink("philo_bonus_tv");
	philo_set->semapore_fork = sem_open("philo_bonus_fork", \
	O_CREAT, 777, philo_set->num);
	if (philo_set->semapore_fork == SEM_FAILED)
		return (2);
	philo_set->semapore_print = sem_open("philo_bonus_print", O_CREAT, 777, 1);
	if (philo_set->semapore_print == SEM_FAILED)
		return (3);
	philo_set->semapore_start = sem_open("philo_bonus_start", O_CREAT, 777, 1);
	if (philo_set->semapore_start == SEM_FAILED)
		return (4);
	philo_set->semapore_tv = sem_open("philo_bonus_tv", O_CREAT, 777, 1);
	if (philo_set->semapore_tv == SEM_FAILED)
		return (5);
	sem_wait(philo_set->semapore_start);
	gettimeofday(&philo_set->start_tv, NULL);
	*philo_set->eat_tv = philo_set->start_tv;
	if (philosophers_fork_start(philo_set, -1) == 1)
		return (5);
	return (0);
}

void	kill_and_wait(t_philo_set *philo_set)
{
	int	i;

	i = -1;
	while (++i < philo_set->num)
	{
		kill(philo_set->pid[i], SIGKILL);
		waitpid(philo_set->pid[i], 0, 0);
	}
	if (philo_set->full_eat_philo != -1)
	{
		kill(philo_set->pid[i], SIGKILL);
		waitpid(philo_set->pid[i], 0, 0);
	}
	sem_post(philo_set->semapore_print);
}

int	main(int argc, char **argv)
{
	t_philo_set	*philo_set;
	int			return_value;

	philo_set = malloc(sizeof(t_philo_set));
	if (philo_set == NULL)
		exit (1);
	if (philo_init(argc, argv, philo_set))
	{
		free_all(&philo_set, argc, 1);
		exit (1);
	}
	philo_set->eat_tv = malloc (sizeof(struct timeval));
	philo_set->end = malloc(sizeof(int));
	*philo_set->end = 0;
	thread_semapore_init(philo_set);
	thread_semapore_init2(philo_set);
	return_value = setting_process(philo_set);
	if (return_value != 0)
	{
		free_all(&philo_set, argc, return_value);
		exit (1);
	}
	sem_post(philo_set->semapore_start);
	waitpid(-1, 0, 0);
	kill_and_wait(philo_set);
	free_all(&philo_set, argc, 6);
	return (0);
}
