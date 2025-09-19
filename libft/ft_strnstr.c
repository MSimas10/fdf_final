/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimek <msimek@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/27 01:19:27 by msimek            #+#    #+#             */
/*   Updated: 2024/11/14 23:21:16 by msimek           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	j;
	size_t	k;

	j = 0;
	if (!*little || (NULL == big && !len))
		return ((char *)big);
	while (*(big + j) && j < len)
	{
		k = 0;
		while (*(big + j + k) == *(little + k) && (k + j) < len)
		{
			if (0 == *(little + k +1))
				return ((char *)big + j);
			++k;
		}
		++j;
	}
	return (NULL);
}
