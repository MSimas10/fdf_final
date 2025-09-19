/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimek <msimek@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/01 15:59:09 by msimek            #+#    #+#             */
/*   Updated: 2024/11/15 06:51:48 by msimek           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	is_in_set(char c, const char *set)
{
	while (*set)
	{
		if (c == *set)
		{
			return (1);
		}
		set++;
	}
	return (0);
}

static int	get_first_position(char const *str, const char *set)
{
	int	i;

	i = 0;
	while (str[i] && is_in_set(str[i], set))
	{
		i += 1;
	}
	return (i);
}

static int	get_last_position(char const *str, const char *set)
{
	int	i;

	i = ft_strlen(str) - 1;
	while (i >= 0 && is_in_set(str[i], set))
	{
		i -= 1;
	}
	return (i);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	int		i;
	int		start;
	int		end;
	int		len;
	char	*trim;

	i = 0;
	if (!s1 || !set)
		return (NULL);
	start = get_first_position(s1, set);
	end = get_last_position(s1, set);
	if (start > end)
		return (ft_strdup(""));
	len = end - start + 1;
	trim = (char *)malloc(len + 1);
	if (!trim)
		return (NULL);
	while (i < len)
	{
		trim[i] = s1[start + i];
		i++;
	}
	trim[len] = '\0';
	return (trim);
}
