/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/09 21:35:10 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/09 21:35:11 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

void    monitor_routine(t_philo_set *philo_set)
{
    int i;

    i = -1;
    sem_wait(philo_set->semapore_start);
    sem_post(philo_set->semapore_start);
    usleep(1000);
    printf ("monitor start\n");
    while (++i < philo_set->num)
        sem_wait(philo_set->semapore_full);
    i = -1;
    sem_wait(philo_set->semapore_print);
    printf ("full_eat\n");
    while (++i < philo_set->num)
        sem_post(philo_set->semapore_full);
}
