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

#ifndef PHILOSOPHERS_BONUS_H
# define PHILOSOPHERS_BONUS_H
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <sys/time.h>
# include <semaphore.h>
# include <signal.h>
# include <pthread.h>
# include <string.h>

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
	int				*end;
	char			**eattv_sem_name;
	char			**end_sem_name;
	sem_t			**eattv_sem;
	sem_t			**end_sem;
	sem_t			*semapore_fork;
	sem_t			*semapore_print;
	sem_t			*semapore_start;
	sem_t			*semapore_tv;
	sem_t			*semapore_full;
	pid_t			*pid;
}	t_philo_set;

int				philosophers_fork_start(t_philo_set *philo_set, int i);
int				setting_process(t_philo_set *philo_set);
int				eat(t_philo_set *philo_set, long long eat_num);
void			only_one_philo_eating(t_philo_set *philo_set);
void			philo_usleep(t_philo_set *philo_set, \
long long usleep_time, struct timeval start_time);
long long		ms_calc2(struct timeval start_time, \
struct timeval current_time);
int				print_fork(t_philo_set *philo_set);
int				philo_atoi(char **argv, t_philo_set *philo_set, int argc);
int				philo_init(int argc, char **argv, t_philo_set *philo_set);
long long		ft_atoi(char *str);
long long		ms_calc(t_philo_set *philo_set, int flag);
void			free_all(t_philo_set **philo_set, int argc, int flag);
void			*start_routine(t_philo_set *philo_set);
void			monitor_routine(t_philo_set *philo_set);
int				fork_error_exit(t_philo_set *philo_set, int i);
void			*thread_monitor(void *arg);
int				thread_semapore_init2(t_philo_set *philo_set);
int				thread_semapore_init(t_philo_set *philo_set);
char			*ft_itoa(int n);
char			*ft_strjoin(char const *s1, char const *s2);
int				philosophers_fork_start(t_philo_set *philo_set, int i);
#endif
