/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/29 21:10:00 by minkyole          #+#    #+#             */
/*   Updated: 2023/07/29 21:10:02 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERE_H
# define PHILOSOPHERE_H
# include <pthread.h>
# include <stdio.h>
# include <unistd.h>
# include <string.h>
# include <stdlib.h>
# include <sys/time.h>

# define eat_tv_mutex 0
# define full_eat_mutex 1
# define end_mutex 2
# define printf_mutex 3
# define start_philo_mutex 4
# define gettimeofday_mutex 5
// eat_tv
// full_eat
// end
// printf
// start_philo
// gettimeofday

typedef struct s_philo_set{
	long long		number_of_philosophers;
	long long		time_to_die;
	long long		time_to_eat;
	long long		time_to_sleep;
	long long		full_eat_philo;
	struct timeval	current_tv;
	struct timeval	*eat_tv;
	struct timeval	start_tv;
	long long		id;
	pthread_mutex_t *mutex;
	int				*full_eat_check;
	int				*end;
}	t_philo_set;

long long	ft_atoi(char *str);

#endif
