/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimek <msimek@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/02 20:57:27 by msimek            #+#    #+#             */
/*   Updated: 2024/11/14 23:17:14 by msimek           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_len(long nbr)
{
	int	count;

	count = 0;
	if (nbr < 0)
	{
		count++;
		nbr = -nbr;
	}
	if (nbr == 0)
		count++;
	while (nbr != 0)
	{
		nbr /= 10;
		count++;
	}
	return (count);
}

char	*ft_itoa(int n)
{
	long	nbr;
	int		len;
	char	*alpha;

	nbr = (long)n;
	len = ft_len(n);
	alpha = (char *)malloc(sizeof(char) * (len + 1));
	if (!alpha)
		return (NULL);
	if (nbr < 0)
	{
		nbr = -nbr;
		alpha[0] = '-';
	}
	alpha[len] = '\0';
	while (nbr > 0)
	{
		alpha[--len] = (nbr % 10) + '0';
		nbr /= 10;
	}
	if (n == 0)
		alpha[0] = '0';
	return (alpha);
}
