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

static int	ft_itoalen(long long n)
{
	int	i;

	i = 0;
	if (n == 0)
		return (1);
	if (n < 0)
	{
		i++;
		n = n * -1;
	}
	while (n != 0)
	{
		n = n / 10;
		i++;
	}
	return (i);
}

char	*ft_itoa(int n)
{
	long long	temp;
	int			count;
	char		*parr;

	temp = n;
	count = ft_itoalen(temp);
	parr = (char *)malloc(count + 1);
	if (parr == 0)
		return (0);
	if (temp < 0)
	{
		temp = temp * -1;
		parr[0] = '-';
	}
	parr[count] = 0;
	count--;
	if (n == 0)
		parr[0] = '0';
	while (temp != 0)
	{
		parr[count] = temp % 10 + '0';
		temp = temp / 10;
		count--;
	}
	return (parr);
}

size_t	ft_strlen(const char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		i++;
	}
	return (i);
}

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	size_t	i;

	i = 0;
	if (dst == (void *)0 && src == (void *)0)
		return (dst);
	while (i < n)
	{
		((char *)dst)[i] = ((char *)src)[i];
		i++;
	}
	return (dst);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	int		all_len;
	char	*parr;

	all_len = 0;
	if (s2 == NULL)
		return ((char *)s1);
	else if (s1 == NULL)
	{
		parr = malloc(ft_strlen(s2) + 1);
		if (parr == 0)
			return (0);
		ft_memcpy(parr, (char *)s2, ft_strlen(s2) + 1);
		return (parr);
	}
	all_len += ft_strlen(s1) + ft_strlen(s2);
	parr = malloc(all_len + 1);
	if (parr == 0)
		return (0);
	ft_memcpy(parr, (char *)s1, ft_strlen(s1));
	ft_memcpy(parr + ft_strlen(s1), (char *)s2, ft_strlen(s2) + 1);
	return (parr);
}

int	free_thread_semapore(t_philo_set *philo_set, int i, int flag, char *id)
{
	int	j;

	j = 0;
	while (j < i)
	{
		sem_close(philo_set->eattv_sem[j]);
		sem_unlink(philo_set->eattv_sem_name[j]);
		free(philo_set->eattv_sem_name[j]);
		j++;
	}
	free(philo_set->eattv_sem_name);
	if (flag == 0)
		return (1);
	free(philo_set->eattv_sem);
	if (flag == 1)
		return (1);	
	free (philo_set->eattv_sem_name);
	if (flag == 2)
		return (1);
	free (id);
	return (1);
}

int	free_thread_semapore2(t_philo_set *philo_set, int i, int flag, char *id)
{
	int	j;

	j = 0;
	while (j < i)
	{
		sem_close(philo_set->end_sem[j]);
		sem_unlink(philo_set->end_sem_name[j]);
		free(philo_set->end_sem_name[j]);
		j++;
	}
	free(philo_set->end_sem_name);
	if (flag == 0)
		return (1);
	free(philo_set->end_sem);
	if (flag == 1)
		return (1);	
	free (philo_set->end_sem_name);
	if (flag == 2)
		return (1);
	free (id);
	return (1);
}

int	thread_semapore_init(t_philo_set *philo_set)
{
	int		i;
	char	*id;

	i = 0;
	philo_set->eattv_sem_name = malloc (sizeof(char *) * philo_set->num);
	if (philo_set->eattv_sem_name == NULL)
		return (1);
    philo_set->eattv_sem = malloc(sizeof(sem_t *) * philo_set->num);
	if (philo_set->eattv_sem == NULL)
		return (free_thread_semapore(philo_set, i, 0, 0));
	while (i < philo_set->num)
	{
		philo_set->eattv_sem_name[i] = malloc(16);
		if (philo_set->eattv_sem_name[i] == NULL)
			return (free_thread_semapore(philo_set, i, 0, id));
		id = ft_itoa(i);
		if (id == NULL)
			return (free_thread_semapore(philo_set, i, 1, id));
		philo_set->eattv_sem[i] = malloc(sizeof (char) * 16);
		if (philo_set->eattv_sem[i] == NULL)
			return (free_thread_semapore(philo_set, i, 2, id));
		philo_set->eattv_sem_name[i] = ft_strjoin("eattv", id);
		if (philo_set->eattv_sem_name[i] == NULL)
			return (free_thread_semapore(philo_set, i, 2, id));
		sem_unlink(philo_set->eattv_sem_name[i]);
		philo_set->eattv_sem[i] = sem_open(philo_set->eattv_sem_name[i], O_CREAT, 777, 1);
		if (philo_set->eattv_sem[i] == SEM_FAILED)
			return (free_thread_semapore(philo_set, i, 2, id));
		free (id);
		i++;
	}
	return (0);
}

int	thread_semapore_init2(t_philo_set *philo_set)
{
	int		i;
	char	*id;

	i = 0;
	philo_set->end_sem_name = malloc (sizeof(char *) * philo_set->num);
	if (philo_set->end_sem_name == NULL)
		return (1);
    philo_set->end_sem = malloc(sizeof(sem_t *) * philo_set->num);
	if (philo_set->end_sem == NULL)
		return (free_thread_semapore2(philo_set, i, 0, 0));
	while (i < philo_set->num)
	{
		philo_set->end_sem_name[i] = malloc(16);
		if (philo_set->end_sem_name[i] == NULL)
			return (free_thread_semapore2(philo_set, i, 0, id));
		id = ft_itoa(i);
		if (id == NULL)
			return (free_thread_semapore2(philo_set, i, 1, id));
		philo_set->end_sem[i] = malloc(sizeof (char) * 16);
		if (philo_set->end_sem[i] == NULL)
			return (free_thread_semapore2(philo_set, i, 2, id));
		philo_set->end_sem_name[i] = ft_strjoin("end", id);
		if (philo_set->end_sem_name[i] == NULL)
			return (free_thread_semapore2(philo_set, i, 2, id));
		sem_unlink(philo_set->end_sem_name[i]);
		philo_set->end_sem[i] = sem_open(philo_set->end_sem_name[i], O_CREAT, 777, 1);
		if (philo_set->end_sem[i] == SEM_FAILED)
			return (free_thread_semapore2(philo_set, i, 2, id));
		free (id);
		i++;
	}
	return (0);
}
