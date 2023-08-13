/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers_setting_bonus.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/09 21:17:09 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/09 21:17:11 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

int	philo_atoi(char **argv, t_philo_set *philo_set, int argc)
{
	philo_set->num = ft_atoi(argv[1]);
	philo_set->time_to_die = ft_atoi(argv[2]);
	philo_set->time_to_eat = ft_atoi(argv[3]);
	philo_set->time_to_sleep = ft_atoi(argv[4]);
	if (philo_set->num < 1 || philo_set->time_to_die < 0 || \
	philo_set->time_to_eat < 0 || philo_set->time_to_sleep < 0 || \
	philo_set->num > 2147483647 || philo_set->time_to_die > 2147483647 || \
	philo_set->time_to_eat > 2147483647 || philo_set->time_to_sleep > \
	2147483647)
	{
		write(2, "input error\n", 12);
		return (1);
	}
	if (argc == 6)
	{
		philo_set->full_eat_philo = ft_atoi(argv[5]);
		if (philo_set->full_eat_philo < 0 || philo_set->full_eat_philo > \
		2147483647)
			return (1);
	}
	else
		philo_set->full_eat_philo = -1;
	return (0);
}

int	philo_malloc_error(t_philo_set *philo_set, int flag)
{
	free(philo_set->pid);
	if (flag == 1)
		return (1);
	free(philo_set->eattv_sem_name);
	if (flag == 2)
		return (1);
	free(philo_set->eattv_sem);
	if (flag == 3)
		return (1);
	free(philo_set->end_sem_name);
	if (flag == 4)
		return (1);
	free(philo_set->end_sem);
	if (flag == 5)
		return (1);
	free(philo_set->eat_tv);
	if (flag == 6)
		return (1);
	free(philo_set->end);
	return (1);
}

int	philo_malloc(t_philo_set *philo_set)
{
	philo_set->pid = malloc(sizeof(pid_t) * philo_set->num);
	if (philo_set->pid == NULL)
		return (1);
	philo_set->eattv_sem_name = malloc (sizeof(char *) * philo_set->num);
	if (philo_set->eattv_sem_name == NULL)
		return (philo_malloc_error(philo_set, 1));
	philo_set->eattv_sem = malloc(sizeof(sem_t *) * philo_set->num);
	if (philo_set->eattv_sem == NULL)
		return (philo_malloc_error(philo_set, 2));
	philo_set->end_sem_name = malloc (sizeof(char *) * philo_set->num);
	if (philo_set->end_sem_name == NULL)
		return (philo_malloc_error(philo_set, 3));
	philo_set->end_sem = malloc(sizeof(sem_t *) * philo_set->num);
	if (philo_set->end_sem == NULL)
		return (philo_malloc_error(philo_set, 4));
	philo_set->eat_tv = malloc (sizeof(struct timeval));
	if (philo_set->eat_tv == NULL)
		return (philo_malloc_error(philo_set, 5));
	philo_set->end = malloc(sizeof(int));
	if (philo_set->end == NULL)
		return (philo_malloc_error(philo_set, 6));
	return (0);
}

int	philo_init(int argc, char **argv, t_philo_set *philo_set)
{
	int	i;

	i = -1;
	if (argc < 5 || argc > 6)
	{
		write(2, "input error\n", 12);
		return (1);
	}
	if (philo_atoi(argv, philo_set, argc) == 1)
		return (1);
	if (philo_malloc(philo_set) == 1)
		return (1);
	*philo_set->end = 0;
	if (argc == 6)
	{
		sem_unlink("philo_bonus_full");
		philo_set->semapore_full = sem_open("philo_bonus_full", \
		O_CREAT, 777, philo_set->num);
		if (philo_set->semapore_full == SEM_FAILED)
			return (philo_malloc_error(philo_set, 7));
	}
	return (0);
}
