/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers_util.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/29 21:21:08 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/13 20:31:00 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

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

	pthread_mutex_lock(&philo_set->mutex[philo_set->num + EAT_MUTEX]);
	if (flag == -1)
	{
		start_time = philo_set->start_tv.tv_sec * 1000000 + \
		philo_set->start_tv.tv_usec;
		current_time = philo_set->current_tv.tv_sec * 1000000 + \
		philo_set->current_tv.tv_usec;
	}
	else
	{
		start_time = philo_set->eat_tv[flag].tv_sec * 1000000 + \
		philo_set->eat_tv[flag].tv_usec;
		current_time = philo_set->current_tv.tv_sec * 1000000 + \
		philo_set->current_tv.tv_usec;
	}
	pthread_mutex_unlock(&philo_set->mutex[philo_set->num + EAT_MUTEX]);
	return ((current_time - start_time) / 1000);
}

int	check_start_philo(t_philo_set *philo_set)
{
	while (1)
	{
		pthread_mutex_lock(&philo_set->mutex[philo_set->num + START_MUTEX]);
		if (*philo_set->start == 1)
		{
			pthread_mutex_unlock(&philo_set->mutex[philo_set->num + \
					START_MUTEX]);
			break ;
		}
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + START_MUTEX]);
		pthread_mutex_lock(&philo_set->mutex[philo_set->num + END_MUTEX]);
		if (*philo_set->end == 1)
		{
			pthread_mutex_unlock(&philo_set->mutex[philo_set->num + END_MUTEX]);
			return (1);
		}
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + END_MUTEX]);
		usleep(100);
	}
	return (0);
}

void	set_eat_time(t_philo_set *philo_set, int flag)
{
	int	i;

	i = -1;
	if (flag == -1)
	{
		while (++i < philo_set->num)
			philo_set->eat_tv[i] = philo_set->start_tv;
	}
	else
	{
		pthread_mutex_lock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
		gettimeofday(&philo_set->current_tv, NULL);
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + TV_MUTEX]);
		pthread_mutex_lock(&philo_set->mutex[philo_set->num + EAT_MUTEX]);
		philo_set->eat_tv[flag - 1] = philo_set->current_tv;
		pthread_mutex_unlock(&philo_set->mutex[philo_set->num + EAT_MUTEX]);
	}
}

void	free_all(t_philo_set **philo_set, pthread_t **philosophers, int flag)
{
	if (flag == 1)
	{
		free(*philo_set);
		return ;
	}
	free((*philo_set)->mutex);
	free((*philo_set)->full_eat_check);
	free((*philo_set)->eat_tv);
	free((*philo_set)->end);
	free((*philo_set)->start);
	free((*philo_set)->fork);
	free(*philo_set);
	free(*philosophers);
}
