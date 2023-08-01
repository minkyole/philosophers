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

void	check_start_philo(t_philo_set *philo_set)
{
	pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + start_philo_mutex]);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + start_philo_mutex]);
}

void set_eat_time(t_philo_set *philo_set, int flag)
{
	int	i = -1;
	if (flag == -1)
	{
		while (++i < philo_set->number_of_philosophers)
			philo_set->eat_tv[i] = philo_set->start_tv;
	}
	else
	{
		pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + gettimeofday_mutex]);
		gettimeofday(&philo_set->current_tv, NULL);
		pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + gettimeofday_mutex]);
		pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + eat_tv_mutex]);
		philo_set->eat_tv[flag - 1] = philo_set->current_tv;
		pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + eat_tv_mutex]);
	}
}

long long  ms_calc(t_philo_set *philo_set, int flag)
{
	long long start_time;
	long long current_time;

	if (flag == -1)
	{
		pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + eat_tv_mutex]);
		start_time = philo_set->start_tv.tv_sec * 1000000 + philo_set->start_tv.tv_usec;
		current_time = philo_set->current_tv.tv_sec * 1000000 + philo_set->current_tv.tv_usec;
		pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + eat_tv_mutex]);
	}
	else
	{
		pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + eat_tv_mutex]);
		start_time = philo_set->eat_tv[flag].tv_sec * 1000000 + philo_set->eat_tv[flag].tv_usec;
		current_time = philo_set->current_tv.tv_sec * 1000000 + philo_set->current_tv.tv_usec;
		pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + eat_tv_mutex]);
	}
	return (current_time - start_time) / 1000;
}

int philo_init(int argc, char **argv, t_philo_set *philo_set)
{
	int	i;

	i = -1;
	if (argc < 5 || argc > 6)
	{
		write(2, "input error\n", 12);
		return (1);
	}
	philo_set->number_of_philosophers = ft_atoi(argv[1]);
	philo_set->time_to_die = ft_atoi(argv[2]);
	philo_set->time_to_eat = ft_atoi(argv[3]);
	philo_set->time_to_sleep = ft_atoi(argv[4]);
	if (argc == 6)
		philo_set->full_eat_philo = ft_atoi(argv[5]);
	else
		philo_set->full_eat_philo = -1;
	philo_set->mutex = malloc(sizeof(pthread_mutex_t) * (philo_set->number_of_philosophers + 6));
	if (philo_set->mutex == NULL)
		return (1);
	philo_set->full_eat_check = malloc(sizeof(int) * philo_set->number_of_philosophers);
	if (philo_set->full_eat_check == NULL)
		return (1);
	philo_set->eat_tv = malloc(sizeof(struct timeval) * philo_set->number_of_philosophers);
	if (philo_set->eat_tv == NULL)
		return (1);
	philo_set->end = malloc(sizeof(int));
	if (philo_set->end == NULL)
		return (1);
	*philo_set->end = 0;
	while (++i < philo_set->number_of_philosophers + 6)
	{
		if (pthread_mutex_init(&philo_set->mutex[i], NULL) != 0)
			return (1);
		philo_set->full_eat_check[i] = 0;
	}
	return (0);
}

int check_full_eat(t_philo_set *philo_set, long long eat_num, int flag)
{
	int	i;

	i = -1;
	if (flag == 1)
	{
		if (philo_set->full_eat_philo == -1)
			return (0);
		pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + full_eat_mutex]);
		if (philo_set->full_eat_check[philo_set->id - 1] == 0 && philo_set->full_eat_philo <= eat_num)
			philo_set->full_eat_check[philo_set->id - 1] = 1;
		pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + full_eat_mutex]);
	}
	else 
	{
		if (philo_set->full_eat_philo == -1)
			return (0);
		pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + full_eat_mutex]);
		while(++i < philo_set->number_of_philosophers)
		{
			if (philo_set->full_eat_check[i] == 0)
			{
				pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + full_eat_mutex]);
				return (0);
			}
		}
		pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + full_eat_mutex]);
		pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + printf_mutex]);
		printf("full_eat check\n");
		pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + printf_mutex]);
		return (1);
	}
	return (0);
}

int is_thinking(t_philo_set *philo_set)
{
	pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + end_mutex]);
	if (*philo_set->end)
	{
		pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + end_mutex]);
		return (1);
	}
	pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + end_mutex]);
	pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + gettimeofday_mutex]);
	gettimeofday(&philo_set->current_tv, NULL);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + gettimeofday_mutex]);
	pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + printf_mutex]);
	printf("%lld %lld is thinking\n", ms_calc(philo_set, -1),philo_set->id);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + printf_mutex]);
	return (0);
}

int is_eating(t_philo_set *philo_set, long long eat_num)
{
	long long	left;
	long long	right;

	left = philo_set->id - 1;
	right = philo_set->id;
	if (philo_set->id == philo_set->number_of_philosophers)
		right = 0;
	if (philo_set->id % 2 == 1)
		pthread_mutex_lock(&philo_set->mutex[left]);
	else
		pthread_mutex_lock(&philo_set->mutex[right]);
	if (philo_set->number_of_philosophers == 1)
	{
		while(1)
		{
			pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + end_mutex]);
			if (*philo_set->end)
			{
				pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + end_mutex]);
				if (philo_set->id % 2 == 1)
					pthread_mutex_unlock(&philo_set->mutex[left]);
				else
					pthread_mutex_unlock(&philo_set->mutex[right]);
				return (1);
			}
			pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + end_mutex]);
		}
	}
	if (philo_set->id % 2 == 1)
		pthread_mutex_lock(&philo_set->mutex[right]);
	else
		pthread_mutex_lock(&philo_set->mutex[left]);
	set_eat_time(philo_set, philo_set->id);
	check_full_eat(philo_set, eat_num, 1);
	pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + end_mutex]);
	if (*philo_set->end)
	{
		pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + end_mutex]);
		pthread_mutex_unlock(&philo_set->mutex[right]);
		pthread_mutex_unlock(&philo_set->mutex[left]);
		return (1);
	}
	pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + end_mutex]);
	pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + gettimeofday_mutex]);
	gettimeofday(&philo_set->current_tv, NULL);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + gettimeofday_mutex]);
	pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + printf_mutex]);
	printf("%lld %lld is eating\n", ms_calc(philo_set, -1), philo_set->id);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + printf_mutex]);
	usleep(philo_set->time_to_eat * 1000);
	pthread_mutex_unlock(&philo_set->mutex[right]);
	pthread_mutex_unlock(&philo_set->mutex[left]);
	return (0);
}

int is_sleeping(t_philo_set *philo_set)
{
	pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + end_mutex]);
	if (*philo_set->end)
	{
		pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + end_mutex]);
		return (1);
	}
	pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + end_mutex]);
	pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + gettimeofday_mutex]);
	gettimeofday(&philo_set->current_tv, NULL);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + gettimeofday_mutex]);
	pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + printf_mutex]);
	printf("%lld %lld is sleeping\n", ms_calc(philo_set, -1), philo_set->id);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + printf_mutex]);
	usleep(philo_set->time_to_sleep * 1000);
	return (0);
}

void *start_routine(void *arg)
{
	t_philo_set	*philo_set;
	long long	eat_num;

	philo_set = arg;
	eat_num = 0;
	check_start_philo(philo_set);
	if (is_thinking(philo_set) == 1)
		return (NULL);
	if (philo_set->id % 2 == 0)
		usleep(philo_set->time_to_eat * 900);
	while (1)
	{
		++eat_num;
		if (is_eating(philo_set, eat_num) == 1)
			break ;
		// usleep(100);
		if (is_sleeping(philo_set) == 1)
			break ;
		// usleep(100);
		if (is_thinking(philo_set) == 1)
			break ;
		usleep(500);
	}
	return (NULL);
}

int check_philosophers(t_philo_set *philo_set)
{
	long long	i;

	i = -1;
	pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + gettimeofday_mutex]);
	gettimeofday(&philo_set->current_tv, NULL);
	pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + gettimeofday_mutex]);
	while(++i < philo_set->number_of_philosophers)
	{
		if (ms_calc(philo_set, i) >= philo_set->time_to_die)
		{
			pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + gettimeofday_mutex]);
			gettimeofday(&philo_set->current_tv, NULL);
			pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + gettimeofday_mutex]);
			pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + printf_mutex]);
			printf("%lld %lld is died  eat time %lld time_to die %lld\n", ms_calc(philo_set, -1), i + 1, ms_calc(philo_set, i), philo_set->time_to_die);
			pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + printf_mutex]);
			return (1);
		}
	}
	return (0);
}

void *monitor_routine(void *arg)
{
	t_philo_set	*philo_set;

	philo_set = arg;
	check_start_philo(philo_set);
	while(1)
	{
		if (check_philosophers(philo_set) == 1)
		{
			pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + end_mutex]);
			*philo_set->end = 1;
			pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + end_mutex]);
			break ;
		}
		usleep(1000);
		if (check_full_eat(philo_set, 0, 2) == 1)
		{
			pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + end_mutex]);
			*philo_set->end = 1;
			pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + end_mutex]);
			break ;
		}
		usleep(1000);
	}
	return (0);
}

int thread_start(t_philo_set *philo_set, pthread_t *philosophers)
{
	int	i;
	t_philo_set *philo_cpy;
	pthread_t	monitor;

	i = -1;
	philosophers = malloc(sizeof(pthread_t) * philo_set->number_of_philosophers);
	if (philosophers == NULL)
		return (1);
	gettimeofday(&philo_set->start_tv, NULL);
	set_eat_time(philo_set, -1);
	pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + start_philo_mutex]);
	if (pthread_create(&monitor, NULL, monitor_routine, philo_set) != 0)
		return (1);
	while(++i < philo_set->number_of_philosophers)
	{
		philo_cpy = malloc(sizeof(t_philo_set));
		if (philo_cpy == NULL)
			return (1);
		memcpy(philo_cpy, philo_set, sizeof(t_philo_set));
		philo_cpy->id = i + 1;
		pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + gettimeofday_mutex]);
		gettimeofday(&philo_set->current_tv, NULL);
		pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + gettimeofday_mutex]);
		pthread_mutex_lock(&philo_set->mutex[philo_set->number_of_philosophers + printf_mutex]);
		printf("%lld %lld has taken a fork\n", ms_calc(philo_set, -1), philo_cpy->id);
		pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + printf_mutex]);
		if (pthread_create(&philosophers[i], NULL, start_routine, philo_cpy) != 0)
			return (1);
	}
	pthread_mutex_unlock(&philo_set->mutex[philo_set->number_of_philosophers + start_philo_mutex]);
	i = -1;
	while(++i < philo_set->number_of_philosophers)
		pthread_join(philosophers[i], NULL);
	pthread_join(monitor, NULL);
	i = -1;
	while(++i < philo_set->number_of_philosophers + 6)
		pthread_mutex_destroy(&philo_set->mutex[i]);
	return (0);
}

int main(int argc, char **argv)
{
	t_philo_set *philo_set;
	pthread_t *philosophers;

	philo_set = malloc(sizeof(t_philo_set));
	philosophers = NULL;
	if (philo_init(argc, argv, philo_set))
		return (1);
	if (thread_start(philo_set, philosophers) != 0)
		return (1);
	
	return (0);
}
