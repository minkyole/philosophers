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

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H
# include <pthread.h>
# include <stdio.h>
# include <unistd.h>
# include <string.h>
# include <stdlib.h>
# include <sys/time.h>

# define EAT_MUTEX 0
# define FULL_MUTEX 1
# define END_MUTEX 2
# define PRINTF_MUTEX 3
# define TV_MUTEX 4
# define START_MUTEX 5

typedef struct s_philo_set{
	long long		num;
	long long		time_to_die;
	long long		time_to_eat;
	long long		time_to_sleep;
	long long		full_eat_philo;
	struct timeval	current_tv;
	struct timeval	*eat_tv;
	struct timeval	start_tv;
	long long		id;
	pthread_mutex_t	*mutex;
	int				*fork;
	int				*full_eat_check;
	int				*end;
	int				*start;
}	t_philo_set;

long long	ft_atoi(char *str);
long long	ms_calc(t_philo_set *philo_set, int flag);
void		*start_routine(void *arg);
void		*monitor_routine(void *arg);
void		set_eat_time(t_philo_set *philo_set, int flag);
int			check_start_philo(t_philo_set *philo_set);
int			eat(t_philo_set *philo_set, long long eat_num, \
long long left, long long right);
int			check_all_philosophers_full_eat(t_philo_set *philo_set);
int			only_one_philo_eating(t_philo_set *philo_set, \
long long left);
int			check_simulation_end(t_philo_set *philo_set, \
long long left, long long right);
int			print_eating(t_philo_set *philo_set, long long left, \
long long right);
int			philo_malloc(t_philo_set *philo_set);
int			philo_init(int argc, char **argv, t_philo_set *philo_set);
void		philo_usleep(t_philo_set *philo_set, long long usleep_time, \
struct timeval start_time);
long long	ms_calc2(struct timeval start_time, struct timeval current_time);
int			print_fork(t_philo_set *philo_set);
int			free_philo_set(t_philo_set *philo_set, int flag);
void		free_all(t_philo_set **philo_set, pthread_t **philosophers, \
int flag);
int			fork_pick(t_philo_set *philo_set, long long fork);
int			fork_unpick(t_philo_set *philo_set, long long fork);
int			fork_take(t_philo_set *philo_set, long long left, long long right);
#endif
