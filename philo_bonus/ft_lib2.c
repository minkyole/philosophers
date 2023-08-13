/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lib2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minkyole <minkyole@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/13 15:20:34 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/13 15:20:37 by minkyole         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

int	ft_itoalen(long long n)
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
