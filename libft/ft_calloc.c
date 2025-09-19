/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimek <msimek@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/27 19:57:35 by msimek            #+#    #+#             */
/*   Updated: 2024/11/14 23:16:23 by msimek           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	unsigned char	*tmp;
	size_t			i;
	size_t			max_size;

	max_size = (size_t)-1;
	tmp = NULL;
	if (nmemb != 0 && size > max_size / nmemb)
		return (NULL);
	tmp = malloc(nmemb * size);
	if (!tmp)
		return (NULL);
	i = 0;
	while (i < nmemb * size)
	{
		tmp[i++] = 0;
	}
	return (tmp);
}
