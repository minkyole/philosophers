/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lib.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/12 17:58:32 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/12 23:00:56 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

int	free_thread_semapore(t_philo_set *philo_set, int i, int flag, char *id)
{
	int	j;

	j = 0;
	while (j + 1 < i)
	{
		sem_close(philo_set->eattv_sem[j]);
		sem_unlink(philo_set->eattv_sem_name[j]);
		free(philo_set->eattv_sem_name[j]);
		j++;
	}
	free(philo_set->eattv_sem_name);
	free(philo_set->eattv_sem);
	if (flag == 1)
		return (1);
	free (id);
	if (flag == 2)
		return (1);
	free (philo_set->eattv_sem_name[j]);
	sem_close(philo_set->eattv_sem[j]);
	sem_unlink(philo_set->eattv_sem_name[j]);
	return (1);
}

int	free_thread_semapore2(t_philo_set *philo_set, int i, int flag, char *id)
{
	int	j;

	j = 0;
	while (j + 1 < i)
	{
		sem_close(philo_set->end_sem[j]);
		sem_unlink(philo_set->end_sem_name[j]);
		free(philo_set->end_sem_name[j]);
		j++;
	}
	free(philo_set->end_sem_name);
	free(philo_set->end_sem);
	if (flag == 1)
		return (1);
	free (id);
	if (flag == 2)
		return (1);
	free (philo_set->end_sem_name[j]);
	return (1);
}

int	thread_semapore_init(t_philo_set *philo_set)
{
	int		i;
	char	*id;

	i = 0;
	while (i < philo_set->num)
	{
		id = ft_itoa(i);
		if (id == NULL)
			return (free_thread_semapore(philo_set, i, 1, id));
		philo_set->eattv_sem_name[i] = ft_strjoin("eattv", id);
		if (philo_set->eattv_sem_name[i] == NULL)
			return (free_thread_semapore(philo_set, i, 2, id));
		sem_unlink(philo_set->eattv_sem_name[i]);
		philo_set->eattv_sem[i] = sem_open(philo_set->eattv_sem_name[i], \
		O_CREAT, 777, 1);
		if (philo_set->eattv_sem[i] == SEM_FAILED)
			return (free_thread_semapore(philo_set, i, 3, id));
		free(id);
		i++;
	}
	return (0);
}

int	thread_semapore_init2(t_philo_set *philo_set)
{
	int		i;
	char	*id;

	i = 0;
	while (i < philo_set->num)
	{
		id = ft_itoa(i);
		if (id == NULL)
			return (free_thread_semapore2(philo_set, i, 1, id));
		philo_set->end_sem_name[i] = ft_strjoin("end", id);
		if (philo_set->end_sem_name[i] == NULL)
			return (free_thread_semapore2(philo_set, i, 2, id));
		sem_unlink(philo_set->end_sem_name[i]);
		philo_set->end_sem[i] = sem_open(philo_set->end_sem_name[i], \
		O_CREAT, 777, 1);
		if (philo_set->end_sem[i] == SEM_FAILED)
			return (free_thread_semapore2(philo_set, i, 3, id));
		free(id);
		i++;
	}
	return (0);
}
