/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers_util_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/09 21:17:14 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/09 21:17:19 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

long long	ft_atoi(char *str)
{
	long long	num;
	int			plus;

	plus = 1;
	num = 0;
	while ((*str >= 9 && *str <= 13) || *str == 32)
		str++;
	if (*str == '+' || *str == '-')
	{
		if (*str == '-')
			plus = plus * -1;
		str++;
	}
	if (!(*str >= '0' && *str <= '9'))
		return (2147483648);
	while (*str >= '0' && *str <= '9')
	{
		num = ((num * 10) + (*str - '0'));
		if ((plus == 1 && num > 2147483647) || num > 2147483648)
			return (num);
		str++;
	}
	if (*str != '\0')
		return (2147483648);
	return (num * plus);
}

long long	ms_calc(t_philo_set *philo_set, int flag)
{
	long long	start_time;
	long long	current_time;

	if (flag == -1)
	{
		start_time = philo_set->start_tv.tv_sec * 1000000 + \
		philo_set->start_tv.tv_usec;
		current_time = philo_set->current_tv.tv_sec * 1000000 + \
		philo_set->current_tv.tv_usec;
	}
	else
	{
		sem_wait(philo_set->end_sem[philo_set->id - 1]);
		start_time = philo_set->eat_tv->tv_sec * 1000000 + \
		philo_set->eat_tv->tv_usec;
		current_time = philo_set->current_tv.tv_sec * 1000000 + \
		philo_set->current_tv.tv_usec;
		sem_post(philo_set->end_sem[philo_set->id - 1]);
	}
	return ((current_time - start_time) / 1000);
}

void	sem_close_all(t_philo_set **philo_set, int flag, int argc)
{
	if (argc == 6)
	{
		sem_close((*philo_set)->semapore_full);
		sem_unlink("philo_bonus_full");
	}
	if (flag == 2)
		return ;
	sem_close((*philo_set)->semapore_fork);
	sem_unlink("philo_bonus_fork");
	if (flag == 3)
		return ;
	sem_close((*philo_set)->semapore_print);
	sem_unlink("philo_bonus_print");
	if (flag == 4)
		return ;
	sem_close((*philo_set)->semapore_start);
	sem_unlink("philo_bonus_start");
	if (flag == 5)
		return ;
	sem_close((*philo_set)->semapore_tv);
	sem_unlink("philo_bonus_tv");
}

void	free_all(t_philo_set **philo_set, int argc, int flag)
{
	int	i;

	i = -1;
	while (++i < (*philo_set)->num)
	{
		sem_close((*philo_set)->eattv_sem[i]);
		sem_close((*philo_set)->end_sem[i]);
		sem_unlink((*philo_set)->eattv_sem_name[i]);
		sem_unlink((*philo_set)->end_sem_name[i]);
		free((*philo_set)->eattv_sem_name[i]);
		free((*philo_set)->end_sem_name[i]);
	}
	free((*philo_set)->eattv_sem_name);
	free((*philo_set)->end_sem_name);
	free((*philo_set)->eattv_sem);
	free((*philo_set)->end_sem);
	free((*philo_set)->pid);
	free((*philo_set)->eat_tv);
	free((*philo_set)->end);
	free(*philo_set);
	sem_close_all(philo_set, flag, argc);
}
